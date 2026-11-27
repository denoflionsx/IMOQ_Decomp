"""Host tests for tools/pcsx2_test.py helpers: python3 tests/test_pcsx2_runner.py"""
import importlib.util
import tempfile
import threading
import time
import unittest
from pathlib import Path

spec = importlib.util.spec_from_file_location('runner', Path(__file__).resolve().parent.parent / 'tools' / 'pcsx2_test.py')
runner = importlib.util.module_from_spec(spec)
spec.loader.exec_module(runner)


class CardFlushWait(unittest.TestCase):
    def test_waits_for_a_write_that_starts_after_the_wait(self):
        with tempfile.TemporaryDirectory() as tmp:
            card = Path(tmp) / 'Mcd001.ps2'
            card.write_bytes(b'old')
            old = time.time() - 3600
            import os
            os.utime(card, (old, old))
            written = []

            def delayed_write():
                time.sleep(1.0)
                card.write_bytes(b'new data')
                written.append(time.time())

            writer = threading.Thread(target=delayed_write)
            writer.start()
            start = time.time()
            self.assertTrue(runner.wait_for_card_flush(Path(tmp), quiet=2, limit=20))
            done = time.time()
            writer.join()
            self.assertTrue(written, 'the delayed write never happened')
            self.assertGreaterEqual(done, written[0] + 2, 'returned before the card was quiet after the write')
            self.assertGreaterEqual(done - start, 2)

    def test_missing_folder(self):
        self.assertFalse(runner.wait_for_card_flush(Path('/nonexistent/card/folder'), quiet=1, limit=2))


class LaunchQuoting(unittest.TestCase):
    def test_paths_with_spaces_stay_whole(self):
        line = runner.subprocess.list2cmdline(['-logfile', r'C:\My Games\log.txt', '--', r'C:\My Games\IMOQ.iso'])
        self.assertEqual(line, r'-logfile "C:\My Games\log.txt" -- "C:\My Games\IMOQ.iso"')


if __name__ == '__main__':
    unittest.main()

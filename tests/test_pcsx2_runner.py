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

    def test_a_new_card_file_restarts_the_quiet_period(self):
        with tempfile.TemporaryDirectory() as tmp:
            created = []

            def delayed_create():
                time.sleep(1.0)
                (Path(tmp) / 'Mcd002.ps2').write_bytes(b'new card')
                created.append(time.time())

            maker = threading.Thread(target=delayed_create)
            maker.start()
            self.assertTrue(runner.wait_for_card_flush(Path(tmp), quiet=2, limit=20))
            done = time.time()
            maker.join()
            self.assertTrue(created, 'the card file was never created')
            self.assertGreaterEqual(done, created[0] + 2, 'returned before the card was quiet after the new file')

    def test_missing_folder(self):
        self.assertFalse(runner.wait_for_card_flush(Path('/nonexistent/card/folder'), quiet=1, limit=2))


class ShutDown(unittest.TestCase):
    def run_shut_down(self, flushed, closed):
        saved = runner.wait_for_card_flush, runner.close, runner.memcard_dir
        runner.wait_for_card_flush = lambda folder: flushed
        runner.close = lambda pid: closed
        runner.memcard_dir = lambda: None
        try:
            return runner.shut_down(1234)
        finally:
            runner.wait_for_card_flush, runner.close, runner.memcard_dir = saved

    def test_clean_shutdown_passes(self):
        self.assertTrue(self.run_shut_down(True, True))

    def test_unverified_flush_fails(self):
        self.assertFalse(self.run_shut_down(False, True))

    def test_forced_close_fails(self):
        self.assertFalse(self.run_shut_down(True, False))


class LaunchQuoting(unittest.TestCase):
    def test_paths_with_spaces_stay_whole(self):
        line = runner.subprocess.list2cmdline(['-logfile', r'C:\My Games\log.txt', '--', r'C:\My Games\IMOQ.iso'])
        self.assertEqual(line, r'-logfile "C:\My Games\log.txt" -- "C:\My Games\IMOQ.iso"')


if __name__ == '__main__':
    unittest.main()

# Drive PCSX2 without window focus, for testing rebuilt disc images (see docs/assets.md).
# PINE (enable it in PCSX2's advanced settings; TCP 127.0.0.1, slot 28011) writes memory, and a small hook in
# ccPad::Read ORs a button mask from INJECT into the pad state each frame, so presses never depend on focus.
#   pcsx2.ps1 -Exe <pcsx2-qt.exe> -Iso <image> -Steps "boot; hook; press start; wait 3; shot C:\path\a.png; quit"
# Steps: boot, hook, wait <seconds>, press <button[+button]> [ms], shot <png>, save <slot>, load <slot>,
# read <address>, quit. Buttons: start select up down left right cross circle square triangle l1 r1 l2 r2 l3 r3.
param([Parameter(Mandatory)][string]$Exe, [string]$Iso, [Parameter(Mandatory)][string]$Steps, [int]$Port = 28011)
$ErrorActionPreference = 'Stop'
$INJECT = 0x000FFF00; $CAVE = 0x000FFE00
$HOOK = 0x00103190; $ORIGINAL = 0x8E430064L    # lw $v1, 0x64($s2) in ccPad::Read, after p0 is in $s0
$BUTTONS = @{ select = 0x0100; l3 = 0x0200; r3 = 0x0400; start = 0x0800; up = 0x1000; right = 0x2000; down = 0x4000;
              left = 0x8000; l2 = 0x0001; r2 = 0x0002; l1 = 0x0004; r1 = 0x0008; triangle = 0x0010; circle = 0x0020;
              cross = 0x0040; square = 0x0080 }
$script:client = $null

function Connect-Pine {
  for ($i = 0; $i -lt 60; $i++) {
    try { $script:client = New-Object System.Net.Sockets.TcpClient('127.0.0.1', $Port); return } catch { Start-Sleep 1 }
  }
  throw "PINE did not accept a connection on port $Port"
}

function Pine([byte]$op, [byte[]]$args_ = @()) {
  if (-not $script:client) { Connect-Pine }
  $stream = $script:client.GetStream()
  $message = [byte[]]::new(5 + $args_.Length)
  [BitConverter]::GetBytes([uint32]$message.Length).CopyTo($message, 0); $message[4] = $op; $args_.CopyTo($message, 5)
  $stream.Write($message, 0, $message.Length)
  $header = [byte[]]::new(4); $read = 0; while ($read -lt 4) { $read += $stream.Read($header, $read, 4 - $read) }
  $size = [BitConverter]::ToUInt32($header, 0); $reply = [byte[]]::new($size - 4); $read = 0
  while ($read -lt $reply.Length) { $read += $stream.Read($reply, $read, $reply.Length - $read) }
  if ($reply[0] -ne 0) { throw "PINE command $op failed" }
  return ,$reply[1..($reply.Length - 1)]
}
function Read32([uint32]$a) { $r = Pine 2 ([BitConverter]::GetBytes($a)); [BitConverter]::ToUInt32([byte[]]$r, 0) }
function Write32([uint32]$a, [uint32]$v) { Pine 6 ([BitConverter]::GetBytes($a) + [BitConverter]::GetBytes($v)) | Out-Null }

function Install-Hook {
  for ($i = 0; $i -lt 120; $i++) { if ((Read32 $HOOK) -eq $ORIGINAL) { break }; Start-Sleep -Milliseconds 500 }
  if ((Read32 $HOOK) -ne $ORIGINAL) { throw ("unexpected instruction at hook: {0:X8}" -f (Read32 $HOOK)) }
  $code = @(0x3C010010,   # lui  $at, 0x10
            0x8C21FF00L,  # lw   $at, -0x100($at)   -> INJECT
            0x02018025,   # or   $s0, $s0, $at
            0x02002027,   # not  $a0, $s0
            0x8E430064L,  # lw   $v1, 0x64($s2)     (the replaced instruction)
            (0x08000000 -bor (($HOOK + 8) -shr 2)),  # j back past the delay slot
            0x00000000)
  Write32 $INJECT 0
  for ($i = 0; $i -lt $code.Count; $i++) { Write32 ($CAVE + 4 * $i) $code[$i] }
  Write32 $HOOK (0x08000000 -bor ($CAVE -shr 2))   # j CAVE; the original 'not $a0, $s0' runs in its delay slot
  "hook installed"
}

function Press([string]$names, [int]$ms = 120) {
  $mask = 0; foreach ($n in $names.Split('+')) { $mask = $mask -bor $BUTTONS[$n.ToLower()] }
  Write32 $INJECT $mask; Start-Sleep -Milliseconds $ms; Write32 $INJECT 0; Start-Sleep -Milliseconds 150
}

function Shot([string]$out) {
  Add-Type -AssemblyName System.Drawing
  if (-not ('Win' -as [type])) { Add-Type @"
using System; using System.Runtime.InteropServices;
public class Win { [StructLayout(LayoutKind.Sequential)] public struct RECT { public int L, T, R, B; }
  [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RECT r);
  [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr h, IntPtr dc, uint flags);
  [DllImport("user32.dll")] public static extern bool SetProcessDPIAware(); }
"@ }
  [Win]::SetProcessDPIAware() | Out-Null
  $p = Get-Process pcsx2-qt | Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1
  $r = New-Object Win+RECT; [Win]::GetWindowRect($p.MainWindowHandle, [ref]$r) | Out-Null
  $bmp = New-Object System.Drawing.Bitmap ($r.R - $r.L), ($r.B - $r.T)
  $g = [System.Drawing.Graphics]::FromImage($bmp); $dc = $g.GetHdc()
  [Win]::PrintWindow($p.MainWindowHandle, $dc, 2) | Out-Null; $g.ReleaseHdc($dc); $bmp.Save($out); "shot $out"
}

foreach ($step in $Steps.Split(';')) {
  $words = $step.Trim().Split(' ', [StringSplitOptions]::RemoveEmptyEntries)
  if (-not $words) { continue }
  switch ($words[0]) {
    'boot'  { Start-Process -FilePath $Exe -ArgumentList @('-fastboot', '--', "`"$Iso`""); "booted" }
    'hook'  { Install-Hook }
    'wait'  { Start-Sleep -Milliseconds ([double]$words[1] * 1000) }
    'press' { Press $words[1] $(if ($words.Count -gt 2) { [int]$words[2] } else { 120 }); "pressed $($words[1])" }
    'shot'  { Shot $words[1] }
    'save'  { Pine 9 @([byte]$words[1]) | Out-Null; "saved state $($words[1])" }
    'load'  { Pine 10 @([byte]$words[1]) | Out-Null; "loaded state $($words[1])" }
    'read'  { "{0:X8}: {1:X8}" -f [uint32]$words[1], (Read32 ([uint32]$words[1])) }
    'quit'  { if ($script:client) { $script:client.Close() }; Stop-Process -Name pcsx2-qt -ErrorAction SilentlyContinue; "quit" }
    default { throw "unknown step $step" }
  }
}

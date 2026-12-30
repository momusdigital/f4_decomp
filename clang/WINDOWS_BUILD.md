# Windows x64 build without a PDB

Use the Steam 1.10.163.0 image, Clang and LLD 21.1.8, the VS 2012
headers and Windows SDK, and the companion f4_decomp_exe checkout
on its clang branch. Run from this source checkout in PowerShell. Adjust the
paths for your machine and keep the output outside the source tree.

```powershell
$env:F4_MSVC_ROOT = 'C:\f4\vs2012'
$env:Path = "C:\f4\llvm\bin;$env:Path"
$builder = 'C:\f4\exe'
$image = 'C:\Program Files (x86)\Steam\steamapps\common\Fallout 4\Fallout4.exe'
$out = 'C:\f4\private-build'
New-Item -ItemType Directory -Path $out -ErrorAction Stop | Out-Null
python clang/build.py --target windows --clang clang.exe --jobs 10 --out "$out\objects" --report "$out\compile.json"
if ($LASTEXITCODE) { throw 'Compilation stopped' }
python clang/test_transform.py "$out\objects"
if ($LASTEXITCODE) { throw 'Transform test failed' }
python "$builder\tools\clang_exe.py" --source . --link --data-only --jobs 12 --image $image --work "$out\link" --objects "$out\objects" --out "$out\Fallout4-Clang.exe"
if ($LASTEXITCODE) { throw 'Link failed' }
```

The test links one method from the actual NiPoint3 object and checks
4,096 transformations, including in-place updates. It needs Windows
development libraries for the test driver's C runtime. The same test
runs with Python 3 and Clang on Linux against Linux objects.

Read `compile.json` for compiler failures and `link/clang.json` for the
original functions retained by address and reason. A successful command
can still leave functions out. In the first clean run without a PDB,
269,737 of 269,826 functions compiled and 265,038 linked from Clang.
LLD linked the remaining 4,788 functions and game data from the Steam
image. The resulting executable is private and still needs the game's
files. Keep the installed executable intact. See [Windows tests](WINDOWS_TESTS.md)
for the separate runtime test setup.

@echo off
set "VS_PATH=C:\Program Files\Microsoft Visual Studio\18\Community"
call "%VS_PATH%\VC\Auxiliary\Build\vcvars64.bat"
msbuild "C:\Users\Sandi\Downloads\CS2-Internal-imguiMenu-main\XAnan CG Intern\STARCOOL.vcxproj" /p:Configuration=Release /p:Platform=x64 /t:Rebuild
pause
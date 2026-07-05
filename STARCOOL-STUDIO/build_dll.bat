@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
msbuild "C:\Users\Sandi\Downloads\CS2-Internal-imguiMenu-main\XAnan CG Intern\XAnan CG Intern.vcxproj" /p:Configuration=Release /p:Platform=x64 /t:Rebuild
pause
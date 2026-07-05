@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
cl /EHsc "C:\Users\Sandi\Downloads\CS2-Internal-imguiMenu-main\XAnan CG Intern\Loader.cpp" /Fe:"C:\Users\Sandi\Downloads\CS2-Internal-imguiMenu-main\XAnan CG Intern\Loader.exe" User32.lib Shell32.lib
del Loader.obj
pause
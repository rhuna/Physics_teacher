@echo off
if exist build rmdir /s /q build
call build_release_run.bat

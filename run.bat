@echo off

if not exist build_out exit

cd build_out
cls

emrun --no_browser --port 8080 --serve_after_close --no_emrun_detect index.html

pause

cd ..
cls

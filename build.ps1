$files = Get-ChildItem src -Recurse -Filter *.c | ForEach-Object { $_.FullName }
$dirs  = Get-ChildItem src -Recurse -Directory | ForEach-Object { "-I" + $_.FullName }
gcc -g -Wall -Isrc $dirs $files -o doom -lSDL3
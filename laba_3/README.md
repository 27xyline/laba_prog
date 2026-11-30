## Сборка и запуск

```sh
make
./build/raster
```
Без `make` программу можно собрать так:

```sh
c++ -Iinclude -std=c++17 -Wall -Wextra -Werror -pedantic src/*.cpp -o raster
./raster
```

Для сборки отчета:
```sh
typst compile report.typ report.pdf
```

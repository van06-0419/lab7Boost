#!/bin/bash
# Создание тестового набора файлов для утилиты bayan.
# 生成 bayan 测试样例目录（默认 ./bayan_test，可传入第一个参数作为路径）。
#
# Использование / 用法:
#   bash make_fixture.sh [директория]

set -euo pipefail

ROOT="${1:-bayan_test}"
mkdir -p "$ROOT"/dir_a "$ROOT"/dir_b/deeper "$ROOT"/excluded "$ROOT"/photos "$ROOT"/data

# 1) Дубликаты: одинаковое содержимое, разные директории и расширения
# 重复组 1：内容相同，目录/后缀/大小写不同
printf 'Hello, World\n' > "$ROOT/world.txt"
cp "$ROOT/world.txt" "$ROOT/dir_a/copy_world.txt"
cp "$ROOT/world.txt" "$ROOT/dir_b/deeper/third_world.txt"
cp "$ROOT/world.txt" "$ROOT/excluded/secret_world.txt"
cp "$ROOT/world.txt" "$ROOT/photos/IMG001.TXT"
cp "$ROOT/world.txt" "$ROOT/other.bin"

# 2) Близкий дубль: тот же размер, но иное содержимое (ложных срабатываний быть не должно)
# 近似文件：尺寸相同、内容不同，不应被判定为重复
printf 'Hello, Worlx\n' > "$ROOT/dir_a/near.txt"

# 3) Совпадает только по первому блоку (при малом S), дальше различается
# 仅首块相同，后续不同，用于验证提前停止
printf 'Hello, C++\n' > "$ROOT/dir_a/cpp.txt"

# 4) Уникальный файл другого размера
# 尺寸不同的唯一文件
printf 'Completely different text here.\n' > "$ROOT/notes.txt"

# 5) Файл меньше минимального размера (1 байт) — отсекается фильтром
# 1 字节小文件，应被最小尺寸过滤
printf 'x' > "$ROOT/small.txt"

# 6) Второй независимый дубликат
# 第二组独立重复文件
printf 'Second group payload 1234567890\n' > "$ROOT/data/alpha.dat"
cp "$ROOT/data/alpha.dat" "$ROOT/data/beta.dat"

echo "Тестовый набор создан: $ROOT"
find "$ROOT" -type f | sort

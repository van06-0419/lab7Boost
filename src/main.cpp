#include "bayan/config.hpp"
#include "bayan/finder.hpp"
#include "bayan/hasher.hpp"
#include "bayan/scanner.hpp"

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

namespace bayan {

void printHelp() {
    std::cout <<
R"(bayan — поиск файлов-дубликатов / 重复文件查找工具

Использование / 用法:
  bayan [опции]

Опции / 参数:
  -d, --dir <path>        директория сканирования (повторяется) / 扫描目录，可重复
  -e, --exclude <path>   директория исключения (повторяется) / 排除目录，可重复
  -l, --level <n>         уровень рекурсии, 0 — только указанная (по умолчанию 0) / 递归深度
      --min-size <bytes>  минимальный размер файла, строго больше (по умолчанию 1) / 最小字节数
  -m, --mask <glob>       маска имени, регистронезависимая (повторяется, по умолчанию *) / 文件名掩码
  -s, --block-size <B>    размер блока S в байтах (по умолчанию 1024) / 块大小
  -H, --hash <name>       crc32 | md5 (по умолчанию crc32) / 哈希算法
  -h, --help              показать справку / 显示帮助
)";
}

// Получить значение следующего аргумента после опции
// 取选项后的下一个参数值
static std::string needValue(int i, int argc, char** argv) {
    if (i + 1 >= argc) {
        throw std::invalid_argument("option " + std::string(argv[i]) +
                                    " requires a value / 缺少参数值");
    }
    return argv[i + 1];
}

Config parseArgs(int argc, char** argv) {
    Config cfg;
    bool help = false;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];

        if (arg == "-h" || arg == "--help") {
            help = true;
        } else if (arg == "-d" || arg == "--dir") {
            cfg.dirs.emplace_back(needValue(i++, argc, argv));
        } else if (arg == "-e" || arg == "--exclude") {
            cfg.excludes.emplace_back(needValue(i++, argc, argv));
        } else if (arg == "-l" || arg == "--level") {
            cfg.depth = std::stoi(needValue(i++, argc, argv));
        } else if (arg == "--min-size") {
            cfg.min_size = std::stoull(needValue(i++, argc, argv));
        } else if (arg == "-m" || arg == "--mask") {
            cfg.masks.push_back(needValue(i++, argc, argv));
        } else if (arg == "-s" || arg == "--block-size") {
            cfg.block_size = std::stoull(needValue(i++, argc, argv));
        } else if (arg == "-H" || arg == "--hash") {
            cfg.hash_name = needValue(i++, argc, argv);
        } else {
            throw std::invalid_argument("unknown option: " + arg +
                                        " / 未知选项");
        }
    }

    if (help) {
        printHelp();
        std::exit(0);
    }
    if (cfg.dirs.empty()) {
        throw std::invalid_argument("no scan directory specified (use -d/--dir) / 未指定扫描目录");
    }
    if (cfg.block_size == 0) {
        throw std::invalid_argument("block size must be > 0 / 块大小必须大于 0");
    }
    if (cfg.depth < 0) {
        throw std::invalid_argument("level must be >= 0 / 深度不能为负");
    }
    return cfg;
}

} // namespace bayan

int main(int argc, char** argv) {
    try {
        const bayan::Config cfg = bayan::parseArgs(argc, argv);
        bayan::Hasher hasher(cfg.hash_name);

        // 1. Сбор кандидатов по правилам фильтрации
        // 1. 按过滤规则收集候选文件
        bayan::Scanner scanner(cfg);
        const auto candidates = scanner.scan();

        // 2. Ленивое сравнение и группировка
        // 2. 惰性比较并分组
        bayan::Finder finder(cfg, hasher);
        for (const auto& item : candidates) {
            finder.add(item.first, item.second);
        }

        // 3. Вывод: один файл на строку, группы разделяются пустой строкой
        // 3. 输出：每行一个文件，组间以空行分隔
        const auto groups = finder.duplicates();
        bool first = true;
        for (const auto& g : groups) {
            if (!first) std::cout << '\n';
            first = false;
            for (const auto& p : g) {
                std::cout << p.string() << '\n';
            }
        }
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "bayan: " << ex.what() << '\n';
        return 1;
    }
}

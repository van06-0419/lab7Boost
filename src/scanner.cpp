#include "bayan/scanner.hpp"

#include <algorithm>
#include <cctype>
#include <unordered_set>

namespace bayan {

namespace fs = boost::filesystem;

namespace {

// Приведение строки к нижнему регистру (для регистронезависимых масок)
// 转小写（用于不区分大小写的掩码匹配）
std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

// Простой глоб-матч без учёта регистра:
// '*' — любая последовательность символов, '?' — ровно один символ.
// 简单不区分大小写的通配匹配：* 匹配任意序列，? 匹配单个字符。
bool globMatch(const std::string& pattern, const std::string& text) {
    const std::string p = toLower(pattern);
    const std::string t = toLower(text);
    const std::size_t pn = p.size();
    const std::size_t tn = t.size();

    std::size_t pi = 0;
    std::size_t ti = 0;
    std::size_t starP = std::string::npos;
    std::size_t starT = 0;

    while (ti < tn) {
        if (pi < pn && (p[pi] == '?' || p[pi] == t[ti])) {
            ++pi;
            ++ti;
        } else if (pi < pn && p[pi] == '*') {
            starP = pi++;
            starT = ti;
        } else if (starP != std::string::npos) {
            pi = starP + 1;
            ti = ++starT;
        } else {
            return false;
        }
    }
    while (pi < pn && p[pi] == '*') ++pi;
    return pi == pn;
}

// other лежит внутри base (или совпадает с base)?
// other 是否位于 base 目录内（或与 base 相同）。
bool startsWith(const fs::path& base, const fs::path& other) {
    auto bi = base.begin();
    auto oi = other.begin();
    for (; bi != base.end() && oi != other.end(); ++bi, ++oi) {
        if (*bi != *oi) return false;
    }
    return bi == base.end();
}

} // namespace

Scanner::Scanner(const Config& cfg) : cfg_(cfg) {}

bool Scanner::excluded(const fs::path& abs) const {
    for (const auto& e : cfg_.excludes) {
        boost::system::error_code ec;
        const fs::path en = fs::absolute(e, ec).lexically_normal();
        if (startsWith(en, abs)) return true;
    }
    return false;
}

bool Scanner::matchMask(const std::string& filename) const {
    // Пустой список масок = '*': подходят все файлы
    // 未指定掩码时视为 '*'，匹配全部文件
    if (cfg_.masks.empty()) return true;
    for (const auto& m : cfg_.masks) {
        if (globMatch(m, filename)) return true;
    }
    return false;
}

std::vector<std::pair<fs::path, std::uintmax_t>> Scanner::scan() const {
    std::vector<std::pair<fs::path, std::uintmax_t>> result;
    // Защита от повторного добавления одного и того же пути
    // 路径去重，避免同一文件被重复加入
    std::unordered_set<std::string> seen;

    for (const auto& dir : cfg_.dirs) {
        boost::system::error_code ec;
        const fs::path root = fs::absolute(dir, ec).lexically_normal();
        if (!fs::is_directory(root, ec)) continue;

        fs::recursive_directory_iterator cur(root, fs::directory_options::none, ec);
        const fs::recursive_directory_iterator end;

        // Обход с предварительной остановкой спуска: для исключённых директорий
        // и директорий глубже заданного уровня вызываем
        // disable_recursion_pending(), чтобы итератор не заходил внутрь,
        // но продолжал обход соседних записей.
        // 遍历中预先阻止下潜：对排除目录与超深目录调用
        // disable_recursion_pending()，不进入其子树，同时继续遍历兄弟条目。

        while (cur != end) {
            if (ec) {
                ec.clear();
                ++cur;
                continue;
            }

            const fs::path p = cur->path();
            boost::system::error_code tec;

            if (excluded(p)) {
                // Не спускаемся в исключённое поддерево
                // 不进入排除子树
                cur.disable_recursion_pending();
                ++cur;
                continue;
            }

            // depth() == 0 — запись непосредственно в корне сканирования
            // depth() == 0 表示条目直接位于扫描根目录下
            if (cur.depth() > cfg_.depth) {
                // Глубже заданного уровня: не спускаемся ещё ниже
                // 超出指定深度：不再继续下潜
                cur.disable_recursion_pending();
                ++cur;
                continue;
            }

            if (!fs::is_regular_file(p, tec)) {
                ++cur;
                continue;
            }

            const fs::path abs = fs::absolute(p, tec).lexically_normal();
            const std::string key = abs.string();
            if (!seen.insert(key).second) {
                ++cur;
                continue;
            }

            const std::uintmax_t sz = fs::file_size(abs, tec);
            if (tec) { ++cur; continue; }
            if (sz <= cfg_.min_size) { ++cur; continue; }
            if (!matchMask(abs.filename().string())) { ++cur; continue; }

            result.emplace_back(abs, sz);
            ++cur;
        }
    }
    return result;
}

} // namespace bayan

#include "bayan/finder.hpp"

#include <algorithm>

namespace bayan {

Finder::Finder(const Config& cfg, const Hasher& hasher)
    : cfg_(cfg), hasher_(hasher) {}

void Finder::add(boost::filesystem::path path, std::uintmax_t size) {
    auto file = std::make_unique<ScannedFile>(std::move(path), size,
                                              hasher_, cfg_.block_size);
    const std::size_t idx = files_.size();
    files_.push_back(std::move(file));

    auto& groups = groups_by_size_[size];
    for (auto& g : groups) {
        // Сравниваем с представителем группы; чтение блоков — ленивое
        // 与组内代表比较；块读取是惰性的
        if (equalContent(*files_[idx], *files_[g.rep])) {
            g.members.push_back(idx);
            return;
        }
    }
    // Файл не совпал ни с одной группой — создаём новую
    // 与现有各组均不同，新建一组
    groups.push_back(Group{idx, {idx}});
}

bool Finder::equalContent(ScannedFile& a, ScannedFile& b) const {
    if (a.size() != b.size()) return false;

    for (std::size_t i = 0; i < a.blockCount(); ++i) {
        // Первый же различающийся блок прекращает сравнение:
        // оставшиеся данные с диска не читаются.
        // 首个不同块即终止比较：剩余数据不再读盘。
        if (a.blockHash(i) != b.blockHash(i)) return false;
    }
    return true;
}

std::vector<std::vector<boost::filesystem::path>> Finder::duplicates() const {
    std::vector<std::vector<boost::filesystem::path>> out;

    for (const auto& kv : groups_by_size_) {
        for (const auto& g : kv.second) {
            if (g.members.size() < 2) continue;

            std::vector<boost::filesystem::path> paths;
            paths.reserve(g.members.size());
            for (const auto m : g.members) {
                paths.push_back(files_[m]->path());
            }
            std::sort(paths.begin(), paths.end());
            out.push_back(std::move(paths));
        }
    }
    return out;
}

} // namespace bayan

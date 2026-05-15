#include "sorter.hpp"
#include "tape.hpp"
#include <algorithm>
#include <stdexcept>
#include <vector>

namespace {

std::size_t ram_size(const std::size_t M) {
    return std::max<std::size_t>(1, M / (2 * sizeof(std::int32_t)));
}

void copy(FileTape& from, FileTape& to) {
    from.rewind();
    to.rewind();
    while (from.can_read()) {
        to.write(from.read());
        to.move_right();
        from.move_right();
    }
}

void process_with_counts(
    FileTape& f1,
    const std::filesystem::path& f2_path,
    const std::filesystem::path& f3_path,
    TapeTiming timing,
    std::vector<std::int32_t>& mem,
    std::size_t cap,
    std::size_t count,
    std::size_t& total2,
    std::size_t& total3
) {
    FileTape f2(f2_path, timing, true);
    FileTape f3(f3_path, timing, true);
    f1.rewind();
    f2.rewind();
    f3.rewind();
    total2 = total3 = 0;
    int cur = 0;
    std::size_t buckets = 0;
    auto flush = [&] {
        if (mem.empty()) return;
        if (count == 1) std::sort(mem.begin(), mem.end());
        FileTape& out = cur ? f3 : f2;
        for (const std::int32_t x : mem) {
            out.write(x);
            out.move_right();
        }
        (cur ? total3 : total2) += mem.size();
        mem.clear();
        if (++buckets == count) {
            cur = 1 - cur;
            buckets = 0;
        }
    };
    while (f1.can_read()) {
        mem.push_back(f1.read());
        f1.move_right();
        if (mem.size() == cap) flush();
    }
    flush();
}

void merge_buckets(
    const std::filesystem::path& f1,
    const std::filesystem::path& f2,
    const std::filesystem::path& f3,
    TapeTiming timing,
    std::size_t bucket,
    std::size_t& lim2,
    std::size_t& lim3
) {
    FileTape t1(f1, timing, true), t2(f2, timing, false), t3(f3, timing, false);
    t1.rewind();
    t2.rewind();
    t3.rewind();

    while (lim2 || lim3) {
        std::size_t l2 = std::min(bucket, lim2), l3 = std::min(bucket, lim3);
        while (l2 || l3) {
            const bool h2 = l2 && t2.can_read(), h3 = l3 && t3.can_read();
            if (!h2 && !h3) break;
            const std::int32_t v2 = h2 ? t2.read() : 0, v3 = h3 ? t3.read() : 0;
            if (!h3 || (h2 && v2 <= v3)) {
                t1.write(v2);
                t1.move_right();
                t2.move_right();
                --l2;
                --lim2;
            } else {
                t1.write(v3);
                t1.move_right();
                t3.move_right();
                --l3;
                --lim3;
            }
        }
    }
}

}

TapeSorter::TapeSorter(TapeTiming timing, const std::size_t M, std::filesystem::path tmp_dir)
    : timing_(timing), M_(M), tmp_dir_(std::move(tmp_dir)) {
    if (M_ < sizeof(std::int32_t)) throw std::runtime_error("M is too small");
}

void TapeSorter::sort(FileTape& input, FileTape& output) {
    std::filesystem::create_directories(tmp_dir_);
    const auto f1 = input.path();
    const auto f3 = output.path();
    const auto f2 = tmp_dir_ / "aux.bin";
    const std::size_t cap = ram_size(M_);
    std::vector<std::int32_t> mem;
    mem.reserve(cap);
    std::size_t total2 = 0, total3 = 0;
    process_with_counts(input, f2, f3, timing_, mem, cap, 1, total2, total3);
    if (!total2 && !total3) {
        output.rewind();
        std::filesystem::remove(f2);
        return;
    }
    if (!total2) {
        output.rewind();
        std::filesystem::remove(f2);
        return;
    }
    if (!total3) {
        FileTape aux(f2, timing_, false);
        copy(aux, output);
        std::filesystem::remove(f2);
        return;
    }
    std::size_t bucket = cap;
    while ((total2 && total3) || bucket == cap) {
        merge_buckets(f1, f2, f3, timing_, bucket, total2, total3);
        bucket *= 2;
        FileTape scratch(f1, timing_, false);
        process_with_counts(scratch, f2, f3, timing_, mem, cap, std::max<std::size_t>(1, bucket / cap), total2, total3);
    }
    if (!total3 && total2) {
        FileTape aux(f2, timing_, false);
        copy(aux, output);
    } else {
        output.rewind();
    }
    std::filesystem::remove(f2);
}

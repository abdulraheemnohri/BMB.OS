#include "paging.hpp"

#include <cassert>
#include <cstdint>
#include <limits>

using namespace bmb::x86;

int main() {
    assert(is_canonical_virtual_address(0x00007FFFFFFFFFFFULL));
    assert(is_canonical_virtual_address(0xFFFF800000000000ULL));
    assert(!is_canonical_virtual_address(0x0000800000000000ULL));
    assert(!is_canonical_virtual_address(0xFFFF7FFFFFFFFFFFULL));
    assert(is_canonical_virtual_address(0x00FFFFFFFFFFFFFFULL, 57));
    assert(is_canonical_virtual_address(0xFF00000000000000ULL, 57));
    assert(!is_canonical_virtual_address(0x0100000000000000ULL, 57));
    assert(!is_canonical_virtual_address(0, 56));

    PageTableIndices ix{1,2,3,4,5};
    assert(decode_page_table_indices(0x00007F123456789AULL, ix));
    assert(ix.pml4 == ((0x00007F123456789AULL >> 39) & 0x1FF));
    assert(ix.pdpt == ((0x00007F123456789AULL >> 30) & 0x1FF));
    assert(ix.pd == ((0x00007F123456789AULL >> 21) & 0x1FF));
    assert(ix.pt == ((0x00007F123456789AULL >> 12) & 0x1FF));
    assert(ix.offset == 0x89A);
    const auto old_ix = ix;
    assert(!decode_page_table_indices(0x0000800000000000ULL, ix));
    assert(ix.pml4 == old_ix.pml4 && ix.offset == old_ix.offset);

    std::uint64_t entry = 0xAA;
    assert(make_page_table_entry_4k(0x12345000,
        kPagingPresent | kPagingWritable | kPagingNoExecute, 36, true, entry));
    assert(entry == (0x12345000 | kPagingPresent | kPagingWritable | kPagingNoExecute));
    const auto previous = entry;
    assert(!make_page_table_entry_4k(0x12345001, kPagingPresent, 36, true, entry));
    assert(entry == previous);
    assert(!make_page_table_entry_4k(0x12345000, kPagingNoExecute, 36, false, entry));
    assert(entry == previous);
    assert(!make_page_table_entry_4k(1ULL << 36, kPagingPresent, 36, true, entry));
    assert(!make_page_table_entry_4k(0x1000, 1ULL << 9, 36, true, entry));
    assert(!make_page_table_entry_4k(0x1000, kPagingPresent, 53, true, entry));

    assert(make_page_directory_entry_2m(0x400000,
        kPagingPresent | kPagingWritable, 40, false, entry));
    assert(entry == (0x400000 | kPagingPresent | kPagingWritable | kPagingLarge));
    const auto previous_large = entry;
    assert(!make_page_directory_entry_2m(0x401000, kPagingPresent, 40, false, entry));
    assert(entry == previous_large);
    assert(!make_page_directory_entry_2m(1ULL << 40, kPagingPresent, 40, false, entry));

    std::uint64_t cr3 = 0;
    assert(make_cr3_value(0x12345000, cr3) && cr3 == 0x12345000);
    assert(!make_cr3_value(0x12345001, cr3) && cr3 == 0x12345000);
    assert(!make_cr3_value(1ULL << 52, cr3));
    return 0;
}

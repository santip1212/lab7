#pragma once

// boost
#include <boost/any.hpp>
#include <boost/program_options.hpp>

#include <iostream>
#include <cstdlib>
#include <memory>
#include <type_traits>
#include <limits>
#include <cassert>
#include <string>
#include <vector>
#include <scoped_allocator>

namespace chunk_alloc_internals
{
    struct MemoryBlock
    {
        void* ptr;
        MemoryBlock* next;
    };

    struct AllocatorState
    {
        MemoryBlock* blocks_head = nullptr;

        ~AllocatorState()
        {
            while (blocks_head)
            {
                MemoryBlock* next = blocks_head->next;
                std::free(blocks_head->ptr);
                std::free(blocks_head);
                blocks_head = next;
            }
        }
    };
}


template <typename T, std::size_t BlockSize = 10>
class ChunkAllocator
{
std::shared_ptr<chunk_alloc_internals::AllocatorState> state_;
public:
    using value_type = T;

    using propagate_on_container_copy_assignment = std::true_type;
    using propagate_on_container_move_assignment = std::true_type;
    using propagate_on_container_swap = std::true_type;

    ChunkAllocator()
        : state_(std::make_shared<chunk_alloc_internals::AllocatorState>())
    {}

    template <typename U, typename = std::enable_if_t<!std::is_same_v<T, U>>>
    ChunkAllocator(const ChunkAllocator<U, BlockSize>& other) noexcept
        : state_(other.state_)
    {}

    ChunkAllocator(const ChunkAllocator&) noexcept = default;
    ChunkAllocator& operator=(const ChunkAllocator&) noexcept = default;

    template <typename U>
    struct rebind
    {
        using other = ChunkAllocator<U, BlockSize>;
    };

    template <typename U, std::size_t B> friend class ChunkAllocator;

    /*void report(T* p, std::size_t n, bool alloc = true) const
    {
        std::cout << (alloc ? "Alloc: " : "Dealloc: ") << sizeof(T) * n
                  << " bytes at " << std::hex << std::showbase
                  << reinterpret_cast<void*>(p) << std::dec << '\n';
    }*/

    [[nodiscard]] T* allocate(std::size_t n)
    {
        if (n == 0) return nullptr;

        if (n > std::numeric_limits<std::size_t>::max() / sizeof(T))
            throw std::bad_array_new_length();

        std::size_t count_to_allocate = (n > BlockSize) ? n : BlockSize;
        std::size_t bytes = count_to_allocate * sizeof(T);

        void* raw_ptr = std::malloc(bytes);
        if (!raw_ptr) throw std::bad_alloc();

        chunk_alloc_internals::MemoryBlock* new_block = static_cast<chunk_alloc_internals::MemoryBlock*>(std::malloc(sizeof(chunk_alloc_internals::MemoryBlock)));
        if (!new_block)
        {
            std::free(raw_ptr);
            throw std::bad_alloc();
        }
        new_block->ptr = raw_ptr;
        new_block->next = state_->blocks_head;
        state_->blocks_head = new_block;

        T* result = static_cast<T*>(raw_ptr);
        //report(result, n, true);

        return result;
    }

    void deallocate(T* p, std::size_t n) noexcept
    {
        if (!p) return;

        chunk_alloc_internals::MemoryBlock** curr = &state_->blocks_head;
        while (*curr)
        {
            if ((*curr)->ptr == p)
            {
                chunk_alloc_internals::MemoryBlock* to_del = *curr;
                *curr = (*curr)->next;
                std::free(to_del->ptr);
                std::free(to_del);
                //report(p, n, false);
                return;
            }
            curr = &((*curr)->next);
        }
    }

    template <typename U, typename... Args>
    void construct(U* p, Args&&... args)
    {
        ::new (static_cast<void*>(p)) U(std::forward<Args>(args)...);
    }

    template <typename U>
    void destroy(U* p) noexcept
    {
        p->~U();
    }

    template <typename T1, typename U, std::size_t B>
    friend bool operator==(const ChunkAllocator<T1, B>& lhs, const ChunkAllocator<U, B>& rhs) noexcept;

    template <typename T1, typename U, std::size_t B>
    friend bool operator!=(const ChunkAllocator<T1, B>& lhs, const ChunkAllocator<U, B>& rhs) noexcept;
};

template <typename T, typename U, std::size_t B>
bool operator==(const ChunkAllocator<T, B>& lhs, const ChunkAllocator<U, B>& rhs) noexcept
{
    return lhs.state_ == rhs.state_;
}

template <typename T, typename U, std::size_t B>
bool operator!=(const ChunkAllocator<T, B>& lhs, const ChunkAllocator<U, B>& rhs) noexcept
{
    return !(lhs == rhs);
}

template <typename T, std::size_t BlockSize = 100>
using ChunkVector = std::vector<
    T,
    std::scoped_allocator_adaptor<ChunkAllocator<T, BlockSize>>
>;

template <std::size_t BlockSize = 100>
using ChunkString = std::basic_string<
    char,
    std::char_traits<char>,
    ChunkAllocator<char, BlockSize>
>;

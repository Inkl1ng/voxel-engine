#pragma once

#include <array>
#include <functional>

#include <glm/glm.hpp>

#include "Block.hpp"

constexpr int chunk_size = 2;
constexpr int blocks_per_chunk { chunk_size * chunk_size * chunk_size };

struct Chunk_pos {
    int x;
    int y;
    int z;

    bool operator==(const Chunk_pos& other) const
    {
        return (x == other.x && y == other.y && z == other.z);
    }

};

// custom hash function so that Chunk_pos can be the key for an unordered_map
template <>
struct std::hash<Chunk_pos>
{
    std::size_t operator()(const Chunk_pos& chunk_pos) const noexcept
    {
        // adapated version of the example hash function given on cppreference

        const size_t x_hash {std::hash<int>{}(chunk_pos.x)};
        const size_t y_hash {std::hash<int>{}(chunk_pos.y)};
        const size_t z_hash {std::hash<int>{}(chunk_pos.z)};
        return ((x_hash ^ (y_hash << 1)) >> 1) ^ (z_hash << 1);
    }
};

class Chunk {
public:
    Chunk(int x_pos, int y_pos, int z_pos);
    Chunk(Chunk_pos pos);

    void set_block(int x, int y, int z, Block block);
    auto get_block(int x, int y, int z) const -> Block;
    auto get_block(glm::ivec3 pos) const -> Block;
    auto get_pos() const -> Chunk_pos;

private:
    std::array<std::array<std::array<Block, chunk_size>, chunk_size>, chunk_size> m_blocks;

    Chunk_pos m_pos;
};

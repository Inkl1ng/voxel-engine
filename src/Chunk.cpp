#include "Chunk.hpp"

#include <array>

namespace {
    void fill_with_default_blocks(
        std::array<std::array<std::array<Block, chunk_size>, chunk_size>, chunk_size>& blocks)
    {
        for (int x{ 0 }; x < chunk_size; ++x) {
            for (int y{ 0 }; y < chunk_size; ++y) {
                for (int z{ 0 }; z < chunk_size; ++z) {
                    blocks[x][y][z] = Block::block_1;
                }
            }
        }
    }
};
Chunk::Chunk(int x_pos, int y_pos, int z_pos)
    : m_pos {x_pos, y_pos, z_pos}
{
    fill_with_default_blocks(m_blocks);
}

Chunk::Chunk(Chunk_pos pos)
    : m_pos {pos}
{
    fill_with_default_blocks(m_blocks);
}

void Chunk::set_block(int x, int y, int z, Block block)
{
    m_blocks[x][y][z] = block;
}

auto Chunk::get_block(int x, int y, int z) const -> Block
{
    return m_blocks[x][y][z];
}

auto Chunk::get_block(glm::ivec3 pos) const -> Block
{
    return m_blocks[pos.x][pos.y][pos.z];
}

auto Chunk::get_pos() const -> Chunk_pos
{
    return m_pos;
}

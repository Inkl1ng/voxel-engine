#include "Chunk.hpp"

Chunk::Chunk(int x_pos, int y_pos, int z_pos)
    : m_pos {x_pos, y_pos, z_pos}
{
}

Chunk::Chunk(Chunk_pos pos)
    : m_pos {pos}
{

}

void Chunk::set_block(int x, int y, int z, Block block)
{
    m_blocks[x][y][z] = block;
}

auto Chunk::get_block(int x, int y, int z) const -> Block
{
    return m_blocks[x][y][z];
}

auto Chunk::get_pos() const -> Chunk_pos
{
    return m_pos;
}
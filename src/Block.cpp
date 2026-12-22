#include "Block.hpp"

auto block_transparent(Block b) -> bool
{
    switch (b) {
    case Block::block_1:
        return false;
    case Block::block_2:
        return true;
    }

    return false;
}

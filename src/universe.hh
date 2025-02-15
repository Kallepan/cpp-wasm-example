#pragma once

#include <algorithm>
#include <array>
#include <iostream>

constexpr size_t ROWS = 100;
constexpr size_t COLS = 100;
constexpr char ALIVE = 'O';
constexpr char DEAD = 'X';

class Universe {
   public:
    explicit Universe() {
        m_map.fill(std::array<char, COLS>{DEAD});

        m_map[0][0] = ALIVE;
        m_map[0][1] = ALIVE;
        m_map[10][10] = ALIVE;
        m_map[10][11] = ALIVE;
        m_map[10][12] = ALIVE;
    };

    const std::array<std::array<char, COLS>, ROWS>& tick() {
        for (size_t i = 0; i < ROWS; i++) {
            for (size_t j = 0; j < COLS; j++) {
                updateCell(i, j);
            }
        }

        std::swap(m_map, m_nextMap);

        std::cout << "Total live cells: " << countTotalLiveCells() << std::endl;
        return m_map;
    }

   private:
    void updateCell(size_t i, size_t j) {
        size_t liveNeighbors = countLiveNeighbors(i, j);
        if (m_map[i][j] == ALIVE) {
            if (liveNeighbors < 2 || liveNeighbors > 3) {
                m_nextMap[i][j] = DEAD;
            }
        } else {
            if (liveNeighbors == 3) {
                m_nextMap[i][j] = ALIVE;
            }
        }
    }

    size_t countTotalLiveCells() const {
        size_t count = 0;
        for (const auto& row : m_map) {
            count += std::count(row.begin(), row.end(), ALIVE);
        }

        return count;
    }

    size_t countLiveNeighbors(const size_t row, const size_t col) const {
        size_t count = 0;
        for (size_t i = std::max(0, static_cast<int>(row) - 1);
             i <= std::min(ROWS - 1, row + 1); ++i) {
            for (size_t j = std::max(0, static_cast<int>(col) - 1);
                 j <= std::min(COLS - 1, col + 1); ++j) {
                if (i == row && j == col) continue;
                if (m_map[i][j] == ALIVE) {
                    count++;
                }
            }
        }

        return count;
    }
    std::array<std::array<char, COLS>, ROWS> m_map, m_nextMap;
};

Universe universe;
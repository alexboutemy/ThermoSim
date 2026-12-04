//
// Created by alexb on 26/11/2026.
//

#ifndef THERMOSIM_MESH_H
#define THERMOSIM_MESH_H
#include <numeric>
#include <vector>

#include "Cell.h"


class Mesh {
private:
    std::vector<Cell> cells_;
public:
    explicit Mesh(std::vector<Cell> cells)
    : cells_(std::move(cells)) {
        if (cells_.empty()) {
            throw std::invalid_argument("Mesh cannot be empty");
        }
    }

    [[nodiscard]] std::size_t getCellCount() const {
        return cells_.size();
    }

    [[nodiscard]] double getTotalLength() const {
        double totalLength=0;
        for (const Cell& cell: cells_) {totalLength+=cell.getLength();}
        return totalLength;
    }

    [[nodiscard]] Cell& getCell(std::size_t index) {
        if (index >= cells_.size()) {
            throw std::out_of_range("Index out of bounds");
        }
        return cells_.at(index);
    }
    [[nodiscard]]  const Cell& getCell(std::size_t index) const {
        if (index >= cells_.size()) {
            throw std::out_of_range("Index out of bounds");
        }
        return cells_.at(index);
    }

    [[nodiscard]] const std::vector<Cell>& getCells() const {
        return cells_;
    }

    [[nodiscard]] double getTotalVolume() const {
        double totalVolume=0;
        for (const Cell& cell: cells_) {totalVolume+=cell.getVolume();}
        return totalVolume;
    }

    [[nodiscard]] double getCellCenter(std::size_t index) const {
        if (index >= cells_.size()) {
            throw std::out_of_range("Index out of bounds");
        }

        double position = std::accumulate(
            cells_.begin(),
            cells_.begin() + index,
            0.0,
            [](double sum, const Cell& cell) {
                return sum + cell.getLength();
            }
        );

        return position + cells_[index].getLength() / 2.0;
    }
};


#endif //THERMOSIM_MESH_H

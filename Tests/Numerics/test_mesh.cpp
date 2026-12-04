//
// Created by alexb on 04/12/2026.
//
#include "Material.h"
#include "Cell.h"
#include "Mesh.h"
#include "gtest/gtest.h"
namespace {
    // Representative aluminium properties in W/(m K), kg/m^3, and J/(kg K).
    const thermosim::physics::Material aluminium(205.0, 2700.0, 900.0);


    // A 10 cm long cell with a 1 cm^2 cross section at room temperature.
    constexpr double roomTemperature = 293.15; // K
    constexpr double cellLength = 0.10; // m
    constexpr double cellArea = 1.0e-4; // m^2

    const Cell cell1=Cell(aluminium, roomTemperature, cellLength, cellArea);
    const Cell cell2=Cell(aluminium, roomTemperature+10, cellLength, cellArea);
    const Cell cell3=Cell(aluminium, roomTemperature+20, cellLength, cellArea);
    const Cell cell4=Cell(aluminium, roomTemperature+30, cellLength, cellArea);
    const Cell cell5=Cell(aluminium, roomTemperature+40, cellLength, cellArea);
}

TEST(MeshTest, ConstructorAcceptsValidValues) {
    std::vector<Cell> cells={cell1, cell2, cell3, cell4, cell5};

    Mesh mesh=Mesh(cells);
    for (std::size_t i = 0; i < cells.size(); ++i) {
        const Cell& actual = mesh.getCell(i);
        const Cell& expected = cells[i];

        EXPECT_DOUBLE_EQ(
            actual.getTemperature(),
            expected.getTemperature()
        );

        EXPECT_DOUBLE_EQ(
            actual.getLength(),
            expected.getLength()
        );

        EXPECT_DOUBLE_EQ(
            actual.getCrossSectionArea(),
            expected.getCrossSectionArea()
        );
    }
}

TEST(MeshTest, ConstructorDoesntAcceptEmptyVector) {
    EXPECT_THROW(Mesh({}),
        std::invalid_argument);
}



TEST(MeshTest, MeshObjectHasCorrectTotalLength) {
    std::vector<Cell> cells={cell1, cell2, cell3, cell4, cell5};
    Mesh mesh=Mesh(cells);
    double ExpectedLength = 0.5;
    EXPECT_DOUBLE_EQ(mesh.getTotalLength(),ExpectedLength);
}

TEST(MeshTest, MeshObjectHasCorrectCellsNumber) {
    std::vector<Cell> cells={cell1, cell2, cell3, cell4, cell5};

    Mesh mesh=Mesh(cells);
    EXPECT_EQ(mesh.getCellCount(),5u);
}

TEST(MeshTest, GetCellReturnsCorrectCell) {
    std::vector<Cell> cells{
        cell1, cell2, cell3, cell4, cell5
    };

    Mesh mesh(cells);

    for (std::size_t i = 0; i < cells.size(); ++i) {
        EXPECT_EQ(
            &mesh.getCell(i),
            &mesh.getCells().at(i)
        );
    }
}

TEST(MeshTest,  GetCellThrowsOnInvalidIndex) {
    std::vector<Cell> cells{
        cell1, cell2, cell3, cell4, cell5
    };

    Mesh mesh(cells);

    EXPECT_THROW(
    mesh.getCell(cells.size()),
    std::out_of_range
    );

    EXPECT_THROW(
        &mesh.getCell(100),
        std::out_of_range
    );
    }

TEST(MeshTest,  GetTotalVolumeReturnsCorrectVolume) {
    std::vector<Cell> cells{
        cell1, cell2, cell3, cell4, cell5
    };

    Mesh mesh(cells);

    EXPECT_DOUBLE_EQ(
    mesh.getTotalVolume(),5*cellLength*cellArea);

}

TEST(MeshTest,  GetCellCenterReturnsCorrectLength) {
    std::vector<Cell> cells{
        cell1, cell2, cell3, cell4, cell5
    };

    Mesh mesh(cells);

    EXPECT_DOUBLE_EQ(
    mesh.getCellCenter(0),(0.5)*cellLength);
    EXPECT_DOUBLE_EQ(
    mesh.getCellCenter(1),(1+0.5)*cellLength);
    EXPECT_DOUBLE_EQ(
    mesh.getCellCenter(2),(2+0.5)*cellLength);
    EXPECT_DOUBLE_EQ(
    mesh.getCellCenter(3),(3+0.5)*cellLength);
    EXPECT_DOUBLE_EQ(
    mesh.getCellCenter(4),(4+0.5)*cellLength);

}
TEST(MeshTest, GetCellCenterWithNonUniformMesh) {
    Mesh nonUniformMesh({
        Cell(aluminium, 300.0, 0.1, cellArea),
        Cell(aluminium, 300.0, 0.2, cellArea),
        Cell(aluminium, 300.0, 0.3, cellArea)
    });

    EXPECT_DOUBLE_EQ(nonUniformMesh.getCellCenter(0), 0.05);
    EXPECT_DOUBLE_EQ(nonUniformMesh.getCellCenter(1), 0.20);
    EXPECT_DOUBLE_EQ(nonUniformMesh.getCellCenter(2), 0.45);
}
TEST(MeshTest,  GetCellCenterThrowOnInvalidIndex) {
    std::vector<Cell> cells{
        cell1, cell2, cell3, cell4, cell5
    };

    Mesh mesh(cells);

    EXPECT_THROW(mesh.getCellCenter(cells.size()),
    std::out_of_range);

    EXPECT_THROW(mesh.getCellCenter(100),
        std::out_of_range);


}
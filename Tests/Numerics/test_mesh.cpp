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

TEST(MeshTest, AcceptsSingleCell) {
    Mesh mesh(std::vector<Cell>{cell1});

    ASSERT_EQ(mesh.getCellCount(), 1u);

    EXPECT_DOUBLE_EQ(
        mesh.getCell(0).getTemperature(),
        cell1.getTemperature()
    );
}

TEST(MeshTest, PreservesCellProperties) {
    std::vector<Cell> cells={cell1, cell2, cell3, cell4, cell5};
    Mesh mesh(cells);

    ASSERT_EQ(mesh.getCellCount(), cells.size());

    for (std::size_t i = 0; i < cells.size(); ++i) {
        SCOPED_TRACE(i);

        const Cell& actual = mesh.getCell(i);
        const Cell& expected = cells.at(i);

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

        const auto& actualMaterial = actual.getMaterial();
        const auto& expectedMaterial = expected.getMaterial();

        EXPECT_DOUBLE_EQ(
            actualMaterial.getConductivity(),
            expectedMaterial.getConductivity()
        );

        EXPECT_DOUBLE_EQ(
            actualMaterial.getDensity(),
            expectedMaterial.getDensity()
        );

        EXPECT_DOUBLE_EQ(
            actualMaterial.getSpecificHeatCapacity(),
            expectedMaterial.getSpecificHeatCapacity()
        );
    }
}

TEST(MeshTest, OwnsIndependentCells) {
    std::vector<Cell> cells={cell1, cell2, cell3, cell4, cell5};
    std::vector<Cell> originalCells = cells;

    Mesh mesh(originalCells);

    originalCells.at(0).setTemperature(500.0);
    originalCells.clear();

    ASSERT_EQ(mesh.getCellCount(), cells.size());

    EXPECT_DOUBLE_EQ(
        mesh.getCell(0).getTemperature(),
        roomTemperature
    );
}
TEST(MeshTest, AcceptsMovedVector) {
    std::vector<Cell> cells={cell1, cell2, cell3, cell4, cell5};
    std::vector<Cell> originalCells = cells;

    const std::size_t expectedSize = originalCells.size();

    Mesh mesh(std::move(originalCells));

    ASSERT_EQ(mesh.getCellCount(), expectedSize);

    for (std::size_t i = 0; i < expectedSize; ++i) {
        SCOPED_TRACE(i);

        EXPECT_DOUBLE_EQ(
            mesh.getCell(i).getTemperature(),
            cells.at(i).getTemperature()
        );
    }
}

TEST(MeshTest, AcceptsHeterogeneousCells) {
    const thermosim::physics::Material steel(
        50.0, 7850.0, 470.0
    );

    std::vector<Cell> heterogeneousCells{
        Cell(aluminium, 300.0, 0.1, 0.0001),
        Cell(steel,     350.0, 0.2, 0.0002),
        Cell(aluminium, 400.0, 0.3, 0.0003)
    };

    Mesh mesh(heterogeneousCells);

    ASSERT_EQ(mesh.getCellCount(), 3u);

    EXPECT_DOUBLE_EQ(
        mesh.getCell(1).getMaterial().getConductivity(),
        steel.getConductivity()
    );

    EXPECT_DOUBLE_EQ(mesh.getCell(1).getLength(), 0.2);
    EXPECT_DOUBLE_EQ(mesh.getCell(1).getCrossSectionArea(), 0.0002);
}

TEST(MeshTest, MeshObjectHasCorrectTotalLength) {
    std::vector<Cell> cells={cell1, cell2, cell3, cell4, cell5};
    Mesh mesh=Mesh(cells);
    double ExpectedLength = 0.5;
    EXPECT_DOUBLE_EQ(mesh.getTotalLength(),ExpectedLength);
}

TEST(MeshTest, GetTotalLengthReturnsCorrectValueWithNonUniformMesh) {
    Mesh nonUniformMesh({
        Cell(aluminium, 300.0, 0.1, cellArea),
        Cell(aluminium, 300.0, 0.2, cellArea),
        Cell(aluminium, 300.0, 0.3, cellArea)
    });
    double ExpectedLength = 0.6;
    EXPECT_DOUBLE_EQ(nonUniformMesh.getTotalLength(),ExpectedLength);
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

TEST(MeshTest, GetCellAllowsModification) {
    Mesh mesh({cell1, cell2});

    Cell& cell = mesh.getCell(0);

    cell.setTemperature(500.0);

    EXPECT_DOUBLE_EQ(
        mesh.getCell(0).getTemperature(),
        500.0
    );

    EXPECT_DOUBLE_EQ(
        mesh.getCell(1).getTemperature(),
        cell2.getTemperature()
    );
}

TEST(MeshTest, GetCellConstOverload) {
    const Mesh mesh({cell1, cell2});

    const Cell& cell = mesh.getCell(0);

    EXPECT_DOUBLE_EQ(
        cell.getTemperature(),
        cell1.getTemperature()
    );

    EXPECT_THROW(
        (void)mesh.getCell(2),
        std::out_of_range
    );
}

TEST(MeshTest, GetCellsReturnsCorrectVector) {
    const Mesh mesh({
        cell1, cell2, cell3, cell4, cell5
    });

    const auto& cells = mesh.getCells();

    ASSERT_EQ(cells.size(), 5u);

    EXPECT_DOUBLE_EQ(
        cells.front().getTemperature(),
        cell1.getTemperature()
    );

    EXPECT_DOUBLE_EQ(
        cells.back().getTemperature(),
        cell5.getTemperature()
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

TEST(MeshTest, GetTotalVolumeReturnsCorrectValueWithNonUniformMesh) {
    Mesh nonUniformMesh({
        Cell(aluminium, 300.0, 0.1, 1.0e-4),
        Cell(aluminium, 300.0, 0.2, 2.0e-4),
        Cell(aluminium, 300.0, 0.3, 3.0e-4)
    });
    double ExpectedVolume =(1.0e-5+4.0e-5+9.0e-5);
    EXPECT_DOUBLE_EQ(nonUniformMesh.getTotalVolume(),ExpectedVolume);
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
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/inspection/HeatmapCellSelection.hpp"
#include "QAccelPlot/series/HeatmapSeries.hpp"

#include <QQmlComponent>
#include <QQmlEngine>
#include <QSignalSpy>
#include <QtTest/QtTest>

#include <memory>
#include <utility>
#include <vector>

namespace QAccelPlot {

namespace {

using Cells = std::vector<std::pair<int, int>>;

// Returns the selected cells as (row, column) pairs, read through the named fields of selectedCells.
Cells selectedCells(const HeatmapCellSelection& selection)
{
    auto cells = Cells{};
    for (const auto& cell : selection.selectedCells()) {
        const auto fields = cell.toMap();
        cells.emplace_back(fields.value(QStringLiteral("row")).toInt(), fields.value(QStringLiteral("column")).toInt());
    }
    return cells;
}

// A heatmap of 4 columns by 3 rows with a selection attached.
struct SelectedHeatmap {
    HeatmapSeries heatmap;
    HeatmapCellSelection selection;

    SelectedHeatmap()
    {
        heatmap.setValuesF(std::vector<float>(12, 1.0f), 4, 3);
        selection.setSeries(&heatmap);
    }
};

} // namespace

class HeatmapCellSelectionTest : public QObject {
    Q_OBJECT

private slots:
    void selectsAndDeselectsSingleCells();
    void selectBlockTakesCornersInAnyOrderAndClamps();
    void clearSelectionDeselectsEverything();
    void maskReplacesTheSelection();
    void maskOfTheWrongSizeIsIgnored();
    void sameShapeDataAndEdgesKeepTheSelection();
    void postedSameShapeDataKeepsTheSelection();
    void shapeChangeClearsTheSelection();
    void droppedRowsMoveTheSelection();
    void droppedColumnsMoveTheSelection();
    void appendedCellsAreUnselected();
    void batchReplacingTheWholeGridClearsTheSelection();
    void loweredCapacityMovesTheSelection();
    void everySignalSeesAMatchingSelection();
    void changingTheSelectionWhileTheGridChangesNotifiesOnce();
    void clearDataClearsTheSelection();
    void seriesChangeClearsTheSelection();
    void replacedSeriesKeepsOnlyApplicationConnections();
    void destroyingTheSeriesDetachesAndClears();
    void secondSelectionOnASeriesIsIgnored();
    void destroyedSelectionFreesTheSeries();
    void qmlReadsNamedFields();
};

void HeatmapCellSelectionTest::selectsAndDeselectsSingleCells()
{
    auto rig = SelectedHeatmap{};
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};
    QCOMPARE(rig.selection.series(), &rig.heatmap);
    QCOMPARE(rig.selection.count(), 0);

    rig.selection.select(2, 1);
    rig.selection.select(0, 3);
    QCOMPARE(changes.count(), 2);
    QCOMPARE(rig.selection.count(), 2);
    QVERIFY(rig.selection.isSelected(2, 1));
    QVERIFY(!rig.selection.isSelected(1, 2));
    QCOMPARE(selectedCells(rig.selection), (Cells{{0, 3}, {2, 1}}));

    rig.selection.select(2, 1);
    rig.selection.select(3, 0);
    rig.selection.select(0, -1);
    rig.selection.deselect(1, 1);
    QCOMPARE(changes.count(), 2);

    rig.selection.deselect(2, 1);
    QCOMPARE(changes.count(), 3);
    QCOMPARE(selectedCells(rig.selection), (Cells{{0, 3}}));
    QVERIFY(!rig.selection.isSelected(5, 5));
}

void HeatmapCellSelectionTest::selectBlockTakesCornersInAnyOrderAndClamps()
{
    auto rig = SelectedHeatmap{};
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.selection.selectBlock(2, 1, 1, 0);
    QCOMPARE(changes.count(), 1);
    QCOMPARE(selectedCells(rig.selection), (Cells{{1, 0}, {1, 1}, {2, 0}, {2, 1}}));

    rig.selection.selectBlock(1, 1, 2, 0);
    QCOMPARE(changes.count(), 1);

    rig.selection.clearSelection();
    rig.selection.selectBlock(-5, 2, 1, 10);
    QCOMPARE(changes.count(), 3);
    QCOMPARE(selectedCells(rig.selection), (Cells{{0, 2}, {0, 3}, {1, 2}, {1, 3}}));

    rig.selection.selectBlock(0, 0, 0, 0);
    QCOMPARE(changes.count(), 4);
    QCOMPARE(rig.selection.count(), 5);
}

void HeatmapCellSelectionTest::clearSelectionDeselectsEverything()
{
    auto rig = SelectedHeatmap{};
    rig.selection.clearSelection();
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};
    QCOMPARE(changes.count(), 0);

    rig.selection.selectBlock(0, 0, 2, 3);
    rig.selection.clearSelection();
    QCOMPARE(changes.count(), 2);
    QCOMPARE(rig.selection.count(), 0);
    QVERIFY(rig.selection.selectedCells().isEmpty());
    rig.selection.clearSelection();
    QCOMPARE(changes.count(), 2);
}

void HeatmapCellSelectionTest::maskReplacesTheSelection()
{
    auto rig = SelectedHeatmap{};
    rig.selection.select(0, 0);
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};

    auto mask = std::vector<std::uint8_t>(12, 0);
    mask[5] = 1;
    mask[11] = 255;
    rig.selection.setMask(std::vector<std::uint8_t>{mask});
    QCOMPARE(changes.count(), 1);
    QCOMPARE(selectedCells(rig.selection), (Cells{{1, 1}, {2, 3}}));

    rig.selection.setMask(std::vector<std::uint8_t>{mask});
    QCOMPARE(changes.count(), 1);

    rig.selection.setMask(std::vector<std::uint8_t>(12, 0));
    QCOMPARE(changes.count(), 2);
    QCOMPARE(rig.selection.count(), 0);
}

void HeatmapCellSelectionTest::maskOfTheWrongSizeIsIgnored()
{
    auto rig = SelectedHeatmap{};
    rig.selection.select(1, 1);
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression{QStringLiteral("mask of 5 bytes")});
    rig.selection.setMask(std::vector<std::uint8_t>(5, 1));
    QCOMPARE(changes.count(), 0);
    QCOMPARE(selectedCells(rig.selection), (Cells{{1, 1}}));
}

void HeatmapCellSelectionTest::sameShapeDataAndEdgesKeepTheSelection()
{
    auto rig = SelectedHeatmap{};
    rig.selection.select(1, 2);
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.heatmap.setValues(std::vector<double>(12, 3.0), 4, 3);
    rig.heatmap.setDataF(std::vector<float>(12, 2.0f), 12);
    rig.heatmap.setXMin(-5.0);
    rig.heatmap.setYMax(50.0);
    rig.heatmap.setXSpacing(HeatmapSeries::Spacing::Log);
    QCOMPARE(changes.count(), 0);
    QCOMPARE(selectedCells(rig.selection), (Cells{{1, 2}}));
}

void HeatmapCellSelectionTest::postedSameShapeDataKeepsTheSelection()
{
    auto rig = SelectedHeatmap{};
    rig.selection.select(2, 3);
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.heatmap.postValuesF(std::vector<float>(12, 7.0f), 4, 3);
    QTRY_COMPARE(rig.heatmap.valueAt(0, 0), 7.0);
    QCOMPARE(changes.count(), 0);
    QCOMPARE(selectedCells(rig.selection), (Cells{{2, 3}}));
}

void HeatmapCellSelectionTest::shapeChangeClearsTheSelection()
{
    auto rig = SelectedHeatmap{};
    rig.selection.select(0, 1);
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.heatmap.setValuesF(std::vector<float>(12, 1.0f), 3, 4);
    QCOMPARE(changes.count(), 1);
    QCOMPARE(rig.selection.count(), 0);

    rig.selection.select(0, 1);
    rig.heatmap.setColumns(6);
    QCOMPARE(changes.count(), 3);
    QCOMPARE(rig.selection.count(), 0);

    rig.selection.select(0, 1);
    rig.heatmap.setValuesF(std::vector<float>(18, 1.0f), 6, 3);
    QCOMPARE(changes.count(), 5);
    QCOMPARE(rig.selection.count(), 0);
}

void HeatmapCellSelectionTest::droppedRowsMoveTheSelection()
{
    auto rig = SelectedHeatmap{};
    rig.heatmap.setCapacity(3);
    rig.selection.select(0, 1);
    rig.selection.select(2, 3);
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.heatmap.appendRowsF(std::vector<float>(4, 2.0f), 1);
    QCOMPARE(selectedCells(rig.selection), (Cells{{1, 3}}));
    QCOMPARE(rig.selection.count(), 1);
    QCOMPARE(changes.count(), 1);
    QVERIFY(rig.selection.isSelected(1, 3));

    rig.heatmap.appendRowsF(std::vector<float>(4, 2.0f), 1);
    QCOMPARE(selectedCells(rig.selection), (Cells{{0, 3}}));
    rig.heatmap.appendRowsF(std::vector<float>(4, 2.0f), 1);
    QCOMPARE(rig.selection.count(), 0);
    QVERIFY(rig.selection.mask().empty());
    QCOMPARE(changes.count(), 3);

    rig.heatmap.appendRowsF(std::vector<float>(4, 2.0f), 1);
    QCOMPARE(changes.count(), 3);
}

void HeatmapCellSelectionTest::droppedColumnsMoveTheSelection()
{
    auto rig = SelectedHeatmap{};
    rig.heatmap.setCapacity(4);
    rig.selection.select(0, 1);
    rig.selection.select(1, 2);
    rig.selection.select(2, 3);
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.heatmap.appendColumnsF(std::vector<float>(6, 2.0f), 2);
    QCOMPARE(selectedCells(rig.selection), (Cells{{1, 0}, {2, 1}}));
    QCOMPARE(changes.count(), 1);
    rig.heatmap.appendColumnsF(std::vector<float>(3, 2.0f), 1);
    QCOMPARE(selectedCells(rig.selection), (Cells{{2, 0}}));
    QCOMPARE(changes.count(), 2);
}

void HeatmapCellSelectionTest::appendedCellsAreUnselected()
{
    auto rig = SelectedHeatmap{};
    rig.selection.select(1, 2);
    rig.selection.select(2, 3);
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.heatmap.appendRowsF(std::vector<float>(8, 2.0f), 2);
    QCOMPARE(rig.selection.mask().size(), std::size_t{20});
    QCOMPARE(selectedCells(rig.selection), (Cells{{1, 2}, {2, 3}}));
    rig.heatmap.appendColumnsF(std::vector<float>(10, 2.0f), 2);
    QCOMPARE(rig.selection.mask().size(), std::size_t{30});
    QCOMPARE(selectedCells(rig.selection), (Cells{{1, 2}, {2, 3}}));
    // No reported row or column changed.
    QCOMPARE(changes.count(), 0);
}

void HeatmapCellSelectionTest::batchReplacingTheWholeGridClearsTheSelection()
{
    auto rig = SelectedHeatmap{};
    rig.heatmap.setCapacity(3);
    rig.selection.selectBlock(0, 0, 2, 3);
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.heatmap.appendRowsF(std::vector<float>(20, 2.0f), 5);
    QCOMPARE(rig.selection.count(), 0);
    QCOMPARE(changes.count(), 1);
}

void HeatmapCellSelectionTest::loweredCapacityMovesTheSelection()
{
    auto rig = SelectedHeatmap{};
    rig.heatmap.appendRowsF(std::vector<float>(4, 2.0f), 1);
    rig.selection.select(0, 0);
    rig.selection.select(3, 2);
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.heatmap.setCapacity(2);
    QCOMPARE(selectedCells(rig.selection), (Cells{{1, 2}}));
    QCOMPARE(changes.count(), 1);
}

// An application connected before the selection was attached reads the selection from every signal of the heatmap.
void HeatmapCellSelectionTest::everySignalSeesAMatchingSelection()
{
    auto heatmap = HeatmapSeries{};
    auto selection = HeatmapCellSelection{};
    heatmap.setValuesF(std::vector<float>(12, 1.0f), 4, 3);
    auto seen = std::vector<Cells>{};
    auto mismatches = 0;
    const auto read = [&] {
        const auto cellCount = static_cast<std::size_t>(heatmap.rows()) * static_cast<std::size_t>(heatmap.columns());
        mismatches += selection.mask().empty() || selection.mask().size() == cellCount ? 0 : 1;
        seen.push_back(selectedCells(selection));
    };
    for (const auto signal : {&HeatmapSeries::columnsChanged, &HeatmapSeries::rowsChanged, &HeatmapSeries::yMinChanged, &HeatmapSeries::yMaxChanged}) {
        connect(&heatmap, signal, &selection, read);
    }
    connect(&heatmap, &HeatmapSeries::countChanged, &selection, read);
    connect(&heatmap, &HeatmapSeries::dataRevisionChanged, &selection, read);
    connect(&heatmap, &HeatmapSeries::valueRangeChanged, &selection, read);
    connect(&selection, &HeatmapCellSelection::selectionChanged, &selection, read);
    selection.setSeries(&heatmap);
    selection.select(1, 2);
    const auto expectOnly = [&](const Cells& expected) {
        QCOMPARE(mismatches, 0);
        QVERIFY(!seen.empty());
        for (const auto& cells : seen) {
            QCOMPARE(cells, expected);
        }
        seen.clear();
    };

    seen.clear();
    heatmap.appendRowsF(std::vector<float>(4, 5.0f), 1);
    expectOnly({{1, 2}});
    heatmap.setCapacity(3);
    expectOnly({{0, 2}});
    // The capacity of 3 now limits the columns, so two of the four are dropped.
    heatmap.appendColumnsF(std::vector<float>(3, 9.0f), 1);
    expectOnly({{0, 0}});
    selection.select(1, 2);
    seen.clear();
    heatmap.setValuesF(std::vector<float>(10, 3.0f), 2, 5);
    expectOnly({});
}

void HeatmapCellSelectionTest::changingTheSelectionWhileTheGridChangesNotifiesOnce()
{
    auto rig = SelectedHeatmap{};
    rig.heatmap.setCapacity(3);
    rig.selection.selectBlock(0, 0, 2, 3);
    connect(&rig.heatmap, &HeatmapSeries::yMinChanged, &rig.selection, &HeatmapCellSelection::clearSelection);
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.heatmap.appendRowsF(std::vector<float>(4, 2.0f), 1);
    QCOMPARE(rig.selection.count(), 0);
    QCOMPARE(changes.count(), 1);
}

void HeatmapCellSelectionTest::clearDataClearsTheSelection()
{
    auto rig = SelectedHeatmap{};
    rig.selection.select(0, 1);
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.heatmap.clearData();
    QCOMPARE(changes.count(), 1);
    QCOMPARE(rig.selection.count(), 0);
}

void HeatmapCellSelectionTest::seriesChangeClearsTheSelection()
{
    auto rig = SelectedHeatmap{};
    auto other = HeatmapSeries{};
    other.setValuesF(std::vector<float>(12, 1.0f), 4, 3);
    rig.selection.select(0, 1);
    auto changes = QSignalSpy{&rig.selection, &HeatmapCellSelection::selectionChanged};
    auto seriesChanges = QSignalSpy{&rig.selection, &HeatmapCellSelection::seriesChanged};

    rig.selection.setSeries(&other);
    QCOMPARE(seriesChanges.count(), 1);
    QCOMPARE(changes.count(), 1);
    QCOMPARE(rig.selection.count(), 0);

    rig.selection.setSeries(nullptr);
    QCOMPARE(seriesChanges.count(), 2);
    QCOMPARE(changes.count(), 1);
    rig.selection.select(0, 0);
    QCOMPARE(rig.selection.count(), 0);
}

void HeatmapCellSelectionTest::replacedSeriesKeepsOnlyApplicationConnections()
{
    auto plot = PlotView{};
    auto rig = SelectedHeatmap{};
    auto other = HeatmapSeries{};
    other.setValuesF(std::vector<float>(12, 1.0f), 4, 3);
    rig.heatmap.setParentItem(&plot);
    other.setParentItem(&plot);
    connect(&rig.heatmap, &HeatmapSeries::nameChanged, &rig.selection, &HeatmapCellSelection::clearSelection);
    connect(&plot, &PlotView::plotRectChanged, &rig.selection, &HeatmapCellSelection::clearSelection);

    rig.selection.setSeries(&other);
    rig.selection.select(0, 1);
    rig.heatmap.setValuesF(std::vector<float>(18, 1.0f), 6, 3);
    QCOMPARE(rig.selection.count(), 1);

    rig.heatmap.setName(QStringLiteral("replaced"));
    QCOMPARE(rig.selection.count(), 0);

    rig.selection.select(0, 1);
    emit plot.plotRectChanged();
    QCOMPARE(rig.selection.count(), 0);
}

void HeatmapCellSelectionTest::destroyingTheSeriesDetachesAndClears()
{
    auto selection = HeatmapCellSelection{};
    auto heatmap = std::make_unique<HeatmapSeries>();
    heatmap->setValuesF(std::vector<float>(4, 1.0f), 2, 2);
    selection.setSeries(heatmap.get());
    selection.select(1, 1);
    auto changes = QSignalSpy{&selection, &HeatmapCellSelection::selectionChanged};
    auto seriesChanges = QSignalSpy{&selection, &HeatmapCellSelection::seriesChanged};

    heatmap.reset();
    QCOMPARE(selection.series(), nullptr);
    QCOMPARE(seriesChanges.count(), 1);
    QCOMPARE(changes.count(), 1);
    QCOMPARE(selection.count(), 0);
}

void HeatmapCellSelectionTest::secondSelectionOnASeriesIsIgnored()
{
    auto rig = SelectedHeatmap{};
    auto second = HeatmapCellSelection{};

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression{QStringLiteral("already has a selection")});
    second.setSeries(&rig.heatmap);
    QCOMPARE(second.series(), nullptr);
    QCOMPARE(rig.selection.series(), &rig.heatmap);

    rig.selection.setSeries(nullptr);
    second.setSeries(&rig.heatmap);
    QCOMPARE(second.series(), &rig.heatmap);
}

void HeatmapCellSelectionTest::destroyedSelectionFreesTheSeries()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValuesF(std::vector<float>(4, 1.0f), 2, 2);
    {
        auto first = HeatmapCellSelection{};
        first.setSeries(&heatmap);
    }
    auto second = HeatmapCellSelection{};
    second.setSeries(&heatmap);
    QCOMPARE(second.series(), &heatmap);
}

void HeatmapCellSelectionTest::qmlReadsNamedFields()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot
        Item {
            property alias selection: selection
            QAccelPlot.HeatmapSeries {
                id: heatmap
                Component.onCompleted: setValues([0, 1, 2, 3, 4, 5], 3)
            }
            QAccelPlot.HeatmapCellSelection { id: selection; series: heatmap }
            function exercise() {
                selection.select(1, 2);
                selection.selectBlock(0, 0, 0, 1);
                selection.deselect(0, 1);
                const cells = selection.selectedCells;
                return [selection.count, selection.isSelected(1, 2), cells[0].row, cells[0].column, cells[1].row, cells[1].column].join(",");
            }
        }
    )",
        QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));

    auto result = QVariant{};
    QVERIFY(QMetaObject::invokeMethod(root.get(), "exercise", Q_RETURN_ARG(QVariant, result)));
    QCOMPARE(result.toString(), QStringLiteral("2,true,0,0,1,2"));
}

} // namespace QAccelPlot

QTEST_MAIN(QAccelPlot::HeatmapCellSelectionTest)

#include "tst_heatmap_cell_selection.moc"

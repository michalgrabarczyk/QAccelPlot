//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/legend/LegendEntry.hpp"

#include <QColor>
#include <QHash>
#include <QList>
#include <QString>
#include <QStringList>
#include <QVariant>

#include <optional>
#include <vector>

namespace QAccelPlot {

class Category;

namespace Internal {

/// \brief A snapshot of the categories of a series, looked up by value or name.
class CategoryTable {
public:
    /// \brief One category: the value data points carry, an optional name, and optional colors.
    struct Entry {
        int value{0};       ///< \brief Value that data points carry.
        QString name;       ///< \brief Name, or empty.
        QColor color;       ///< \brief Fill color, or invalid to use the series color.
        QColor borderColor; ///< \brief Border color, or invalid to use the series border color.
    };

    /// \brief Takes a snapshot of \a categories, skipping null entries.
    ///
    /// Skips a category whose value an earlier one has. A name shared by several categories refers to the
    /// first of them. \c problems() describes each later category.
    static CategoryTable fromCategories(const QList<Category*>& categories);

    /// \brief Returns true when there are no categories.
    bool empty() const;
    /// \brief Returns the categories in list order.
    const std::vector<Entry>& entries() const;
    /// \brief Returns a description of each category the snapshot skipped or could not name.
    const QStringList& problems() const;

    /// \brief Returns the color of the category with \a value, or an invalid color when it has none.
    QColor color(int value) const;
    /// \brief Returns the border color of the category with \a value, or an invalid color when it has none.
    QColor borderColor(int value) const;
    /// \brief Returns the name of the category with \a value, or an empty string when it has none.
    QString name(int value) const;

    /// \brief Returns the lookup slot of \a category: its position in the list plus one, or 0 when
    /// it is \c std::nullopt or not listed.
    ///
    /// Renderers draw slot 0 in the series colors and look up the colors of every other slot.
    int slot(std::optional<int> category) const;
    /// \brief Returns the number of slots, slot 0 included.
    int slotCount() const;
    /// \brief Returns whether every category has the same slot in \a other.
    bool sameSlots(const CategoryTable& other) const;

    /// \brief Returns the category in \a value, the \c category of the QML data point at \a index.
    ///
    /// A number must be a whole number; a string is a category name. Returns \c std::nullopt for a
    /// missing or null \a value, and for any other value, which logs a warning naming \a seriesName.
    std::optional<int> dataPointCategory(const QVariant& value, const char* seriesName, qsizetype index) const;

    /// \brief Returns one legend entry per category: \a seriesEntry with the category's name and color.
    ///
    /// A category without a name is labeled with its value; one without a color keeps the series color.
    QList<LegendEntry> legendEntries(const LegendEntry& seriesEntry) const;

private:
    // Returns the category with \a value, or nullptr.
    const Entry* find(int value) const;
    // Indexes the categories for lookups by value: densely when their values are close, otherwise hashed.
    void buildValueIndex();

    std::vector<Entry> entries_;
    QStringList problems_;
    // Index into entries_ per value from denseMin_, or -1; empty when the values are too far apart.
    std::vector<int> denseIndex_;
    int denseMin_{0};
    QHash<int, int> hashedIndex_;
    QHash<QString, int> valueByName_;
};

} // namespace Internal
} // namespace QAccelPlot

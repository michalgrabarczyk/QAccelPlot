# QAccelPlot

A hardware-accelerated Qt Quick plotting library: series of data drawn against axes inside a plot.

## Language

**Axis label**:
The text beside an axis or color bar naming the quantity it shows, with its unit, such as "Distance (mm)". Distinct from the tick labels.
_Avoid_: axis title, title

**Body**:
The filled part of a candle in the candlestick style, spanning from its open to its close.

**Bound tick**:
A major tick at the lower or upper viewport bound of an axis or color bar, labeled with the bound's value, placed when the ticker's tick placement asks for bounds. Its label resolves to the third significant digit of the visible span, or on a logarithmic axis shows at least three significant digits of its own value, and is aligned inward.
_Avoid_: edge tick, end tick, limit tick

**Calendar step**:
The spacing of major ticks at round local clock times and calendar dates, such as 15 minutes, 6 hours, a week, or 3 months, on an axis or color bar with date-time labels.
_Avoid_: time step, date step

**Candle**:
The mark a candlestick series draws for one data point (x, open, high, low, close), in either style: a body with a wick, or an OHLC bar.
_Avoid_: bar, stick, OHLC (as a noun for the mark)

**Capacity**:
The largest number of data points a line curve keeps, or of rows or columns a heatmap keeps in the direction it scrolls. A full series drops its oldest ones as new ones are appended.
_Avoid_: max points, buffer size, history length

**Cell span**:
The span of one heatmap cell in data units, in the direction the heatmap scrolls: how far its grid moves for each row or column dropped. Negative for a grid that runs toward smaller values.
_Avoid_: cell size, step, resolution

**Color value**:
The value of a data point that a colormap maps to a color: a point value of a point cloud, a cell value of a heatmap, or a bar's value or position, as its color source selects. An unset bound of the colormap's value range resolves from the color values the colormap can map: finite ones, and under a log-scale colormap positive ones.
_Avoid_: scalar, intensity, z value

**Data point**:
One entry of a series' data in data coordinates: a point of a line curve or point cloud, a rectangle, a bar, a band slice (x, low, high), an error bar (x, y, low, high), or a candle (x, open, high, low, close), together with its per-data-point attributes such as a point value or a category.
_Avoid_: datapoint, record, sample (for series data)

**Data range**:
The smallest and largest valid coordinate along one axis: a series' data range covers its data points, and an axis' data range covers those of every series bound to it. A coordinate is valid when it is finite and, on a log axis, positive. In code, one dimension's data range is a `Range`.
_Avoid_: extent, bounds, data limits

**Error bar**:
The capped line an error bar series draws at one data point, from its low to its high bound along one axis. The data point's value is the coordinate on that axis that the bounds belong to.
_Avoid_: whisker, error range

**Explicit tick**:
A major tick at a value the application lists in the ticker's `tickValues`, instead of a calculated round value. Its label has the decimals its value needs, up to a limit, or on a logarithmic axis is a power of ten when its value is one. Distinct from a bound tick: an explicit tick at a viewport bound is an ordinary tick, unless the tick placement asks for bounds and it merges into the bound tick.
_Avoid_: custom tick, manual tick, fixed tick

**Limits**:
The range an axis' viewport range must stay inside, so that panning and zooming never show space beyond it, and the smallest span it may zoom in to (`minSpan`, in data units). Each bound and the smallest span are optional; the bounds win over the smallest span. Distinct from the data range, which the limits may follow through a binding.
_Avoid_: clamp range, pan limits, data limits

**Hovered data point**:
The data point under the cursor that a bar, rectangle, candlestick, error bar, or point cloud series reports as `hoveredIndex`. A series with a `hoverColor` draws it in that color; an invalid hover color highlights no data point. A data change that removes it, or the cursor leaving the series, clears it.
_Avoid_: hovered record, hovered item, highlighted point

**OHLC bar**:
A candle in the OHLC style: a line from its low to its high, with the open as a tick to the left and the close as a tick to the right.
_Avoid_: bar (alone)

**Out-of-domain value**:
A value that has no position on an axis: an infinite one or, on a log axis, one at or below zero. It lies beyond every value the axis shows, so what is drawn at it reaches the plot edge on that side: the edge of the smallest values for negative infinity and for values at or below zero on a log axis. Distinct from a finite value outside the viewport range, which has a position outside the plot area, and from NaN, which is no value.
_Avoid_: unmappable value, invalid value, off-axis value

**Pivot**:
The value along a range that stays put when the range is zoomed, widened, or resized, given as a position from 0 at the range's min to 1 at its max. It is the range's center by default, and the value under the cursor for a wheel zoom. Distinct from the aspect ratio, and from the anchor axis of an aspect lock.
_Avoid_: anchor, fixed point, fixed ratio, center ratio, zoom center, ratio (for this position)

**Plot area**:
The rectangle of a plot that its series are drawn in, reported as `plotRect`: what the padding and the axes around it leave of the item.
_Avoid_: canvas, data area, viewport (for the rectangle)

**Primary axis**:
The axis next to the plot area on one of its sides: `xAxis`, `yAxis`, `x2Axis`, or `y2Axis`. An extra axis, one of `extraAxes`, is stacked beyond the primary axis on its own side.
_Avoid_: main axis, slot

**Range**:
An interval of values along one dimension, from its min to its max, such as a data range, a viewport range, or a colormap's value range. Call every such interval a range, and several of them ranges, in identifiers, comments, and docs. A range whose min is above its max is reversed: a viewport range is reversed on a reversed axis, and a colormap's value range can be too; a data range never is. One end of a range is a bound, and max minus min is its span, negative for a reversed range.
_Avoid_: extent, bounds, limits, interval (for a range); extent (for a span)

**Range padding**:
The space a viewport range that follows the data leaves beyond it, as a fraction of the span (`rangePadding`). A fit leaves it beyond both ends of the data range, measured in `log10` space on a log axis; a scrolling axis leaves it after the newest data point only, as a fraction of the visible span of data, and there it is called the gap. Distinct from the plot's `padding`, the space in pixels around the axes.
_Avoid_: margin, padding (alone)

**Requested range**:
The viewport range last asked of an axis by code, a rescale, or a rectangle zoom, moved and scaled by later panning and wheel zooming. An axis in an aspect lock remembers it, because the lock and the limits may show another range; for any other axis it is the viewport range.
_Avoid_: target range, original range, base range

**Sample**:
A raw input value that a histogram counts into a bin.
_Avoid_: data point (for histogram input)

**Tick label**:
The text at a major tick giving its value.

**Unit**:
The base unit of the values an axis or color bar shows, written without a prefix, such as "m" or "s". The data is always in this unit.

**Unit prefix**:
The SI prefix a value is written with, such as "m" (milli) in "12.3 mm". An axis or color bar either shares one unit prefix across its tick labels, chosen from the visible range and usually shown in the axis label ("Distance (mm)"), or gives each tick label its own ("500 mm, 1 m").
_Avoid_: display prefix, multiplier, SI scale

**Up candle / Down candle**:
A candle whose close is at or above its open is an up candle; one whose close is below its open is a down candle.
_Avoid_: rising, falling, increasing, decreasing, bullish, bearish

**Wick**:
The line of a candle in the candlestick style, from its low to its high, behind the body.
_Avoid_: shadow, tail

**Zero line**:
The line at X = 0 or Y = 0 that a grid draws in its own color and width, in place of its grid line there.
_Avoid_: baseline, axis line, origin line

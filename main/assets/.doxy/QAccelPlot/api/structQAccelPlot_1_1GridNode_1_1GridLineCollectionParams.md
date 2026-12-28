








# Struct QAccelPlot::GridNode::GridLineCollectionParams



[**ClassList**](annotated.md) **>** [**GridLineCollectionParams**](structQAccelPlot_1_1GridNode_1_1GridLineCollectionParams.md)




























## Public Attributes

| Type | Name |
| ---: | :--- |
|  const [**Axis**](classQAccelPlot_1_1Axis.md) \* | [**axis**](#variable-axis)  <br> |
|  bool | [**gridLinesVisible**](#variable-gridlinesvisible)  <br> |
|  std::function&lt; QRectF(qreal dataValue, qreal halfWidth)&gt; | [**makeRect**](#variable-makerect)  <br> |
|  bool | [**subGridLinesVisible**](#variable-subgridlinesvisible)  <br> |
|  const [**ZeroLine**](classQAccelPlot_1_1ZeroLine.md) \* | [**zeroLine**](#variable-zeroline)  <br> |
|  QVector&lt; QRectF &gt; \* | [**zeroLineRects**](#variable-zerolinerects)  <br> |












































## Public Attributes Documentation





### variable axis {#variable-axis}

```C++
const Axis* QAccelPlot::GridNode::GridLineCollectionParams::axis;
```




<hr>




### variable gridLinesVisible {#variable-gridlinesvisible}

```C++
bool QAccelPlot::GridNode::GridLineCollectionParams::gridLinesVisible;
```




<hr>




### variable makeRect {#variable-makerect}

```C++
std::function<QRectF(qreal dataValue, qreal halfWidth)> QAccelPlot::GridNode::GridLineCollectionParams::makeRect;
```




<hr>




### variable subGridLinesVisible {#variable-subgridlinesvisible}

```C++
bool QAccelPlot::GridNode::GridLineCollectionParams::subGridLinesVisible;
```




<hr>




### variable zeroLine {#variable-zeroline}

```C++
const ZeroLine* QAccelPlot::GridNode::GridLineCollectionParams::zeroLine;
```




<hr>




### variable zeroLineRects {#variable-zerolinerects}

```C++
QVector<QRectF>* QAccelPlot::GridNode::GridLineCollectionParams::zeroLineRects;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/grid/GridNode.hpp`


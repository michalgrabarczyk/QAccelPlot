








# Class QAccelPlot::TickLabelFormatter



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**TickLabelFormatter**](classQAccelPlot_1_1TickLabelFormatter.md)



_Abstract base class for tick label formatters._ [More...](#detailed-description)

* `#include <TickLabelFormatter.hpp>`



Inherits the following classes: QObject


Inherited by the following classes: [QAccelPlot::DateTimeTickLabelFormatter](classQAccelPlot_1_1DateTimeTickLabelFormatter.md),  [QAccelPlot::NumericTickLabelFormatter](classQAccelPlot_1_1NumericTickLabelFormatter.md),  [QAccelPlot::TextTickLabelFormatter](classQAccelPlot_1_1TextTickLabelFormatter.md),  [QAccelPlot::UnitTickLabelFormatter](classQAccelPlot_1_1UnitTickLabelFormatter.md)


## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1TickLabelFormatter["QAccelPlot::TickLabelFormatter"]

  external_base_classQAccelPlot_1_1TickLabelFormatter_1["QObject"]
  external_base_classQAccelPlot_1_1TickLabelFormatter_1 --> classQAccelPlot_1_1TickLabelFormatter

  classQAccelPlot_1_1DateTimeTickLabelFormatter["QAccelPlot::DateTimeTickLabelFormatter"]
  classQAccelPlot_1_1TickLabelFormatter --> classQAccelPlot_1_1DateTimeTickLabelFormatter
  click classQAccelPlot_1_1DateTimeTickLabelFormatter "../classQAccelPlot_1_1DateTimeTickLabelFormatter/" "Open QAccelPlot::DateTimeTickLabelFormatter"

  classQAccelPlot_1_1NumericTickLabelFormatter["QAccelPlot::NumericTickLabelFormatter"]
  classQAccelPlot_1_1TickLabelFormatter --> classQAccelPlot_1_1NumericTickLabelFormatter
  click classQAccelPlot_1_1NumericTickLabelFormatter "../classQAccelPlot_1_1NumericTickLabelFormatter/" "Open QAccelPlot::NumericTickLabelFormatter"

  classQAccelPlot_1_1TextTickLabelFormatter["QAccelPlot::TextTickLabelFormatter"]
  classQAccelPlot_1_1TickLabelFormatter --> classQAccelPlot_1_1TextTickLabelFormatter
  click classQAccelPlot_1_1TextTickLabelFormatter "../classQAccelPlot_1_1TextTickLabelFormatter/" "Open QAccelPlot::TextTickLabelFormatter"

  classQAccelPlot_1_1UnitTickLabelFormatter["QAccelPlot::UnitTickLabelFormatter"]
  classQAccelPlot_1_1TickLabelFormatter --> classQAccelPlot_1_1UnitTickLabelFormatter
  click classQAccelPlot_1_1UnitTickLabelFormatter "../classQAccelPlot_1_1UnitTickLabelFormatter/" "Open QAccelPlot::UnitTickLabelFormatter"

```
























## Public Properties

| Type | Name |
| ---: | :--- |
| property int | [**decimals**](classQAccelPlot_1_1TickLabelFormatter.md#property-decimals-12)  <br>_Number of decimal places of the tick labels, counted in the displayed unit. Default: automatic, matched to the tick step._  |
| property QML\_ANONYMOUSQJSValue | [**tickLabel**](classQAccelPlot_1_1TickLabelFormatter.md#property-ticklabel-12)  <br>_Optional JavaScript callback_ `function(value, tickStep)` _that overrides_`doFormat()` _._ |




## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**decimalsChanged**](classQAccelPlot_1_1TickLabelFormatter.md#signal-decimalschanged)  <br>_Emitted when the decimals property changes._  |
| signal void | [**formatChanged**](classQAccelPlot_1_1TickLabelFormatter.md#signal-formatchanged)  <br>_Emitted whenever a property that affects formatted output changes._  |
| signal void | [**tickLabelChanged**](classQAccelPlot_1_1TickLabelFormatter.md#signal-ticklabelchanged)  <br>_Emitted when the tickLabel property changes._  |




## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**TickLabelFormatter**](#function-ticklabelformatter) (QObject \* parent=nullptr) <br>_Constructs a_ [_**TickLabelFormatter**_](classQAccelPlot_1_1TickLabelFormatter.md) _with the given__parent_ _._ |
|  int | [**decimals**](#function-decimals-22) () const<br>_Returns the number of decimal places of the tick labels, or_ `-1` _while automatic._ |
|  QString | [**format**](#function-format) (qreal value, qreal tickStep) const<br>_Returns the display string for_ _value_ _at the given__tickStep_ _._ |
|  QString | [**formatLogTick**](#function-formatlogtick) (qreal value) const<br>_Returns the display string for a major tick at_ _value_ _on a logarithmic axis._ |
|  [**TickSetLabels**](structQAccelPlot_1_1TickSetLabels.md) | [**formatTicks**](#function-formatticks) (const [**TickSet**](structQAccelPlot_1_1TickSet.md) & tickSet) const<br>_Returns the tick labels and unit text for the visible major ticks in_ _tickSet_ _._ |
|  QString | [**formatValue**](#function-formatvalue) (qreal value, qreal resolution, const [**TickSetFormat**](structQAccelPlot_1_1TickSetFormat.md) & tickSetFormat) const<br>_Returns the readout text for_ _value_ _, resolved to__resolution_ _, following__tickSetFormat_ _._ |
| virtual qreal | [**minimumTickStep**](#function-minimumtickstep) () const<br>_Returns the smallest major tick step a linear axis may use with this formatter._  |
|  void | [**resetDecimals**](#function-resetdecimals) () <br>_Restores automatic decimals, matched to the tick step._  |
|  void | [**setDecimals**](#function-setdecimals) (int decimals) <br>_Sets the number of decimal places of the tick labels to_ _decimals_ _._ |
|  void | [**setTickLabel**](#function-setticklabel) (const QJSValue & tickLabel) <br>_Sets the JavaScript override callback to_ _tickLabel_ _._ |
|  QJSValue | [**tickLabel**](#function-ticklabel-22) () const<br>_Returns the optional JavaScript override callback._  |
| virtual std::optional&lt; [**AxisTickValues**](structQAccelPlot_1_1AxisTickValues.md) &gt; | [**tickValues**](#function-tickvalues) (const [**TickRequest**](structQAccelPlot_1_1TickRequest.md) & request) const<br>_Returns the values that get ticks on a linear axis showing the range in_ _request_ _._ |
























## Protected Functions

| Type | Name |
| ---: | :--- |
| virtual QString | [**doFormat**](#function-doformat) (qreal value, qreal tickStep) const = 0<br>_Subclass entry point — returns the formatted label for_ _value_ _._ |
| virtual QString | [**doFormatLogTick**](#function-doformatlogtick) (qreal value) const<br>_Subclass entry point for log-scale major ticks — returns the label for_ _value_ _._ |
| virtual QString | [**doFormatTick**](#function-doformattick) (qreal value, qreal tickStep) const<br>_Subclass entry point for a major tick label — returns the label for_ _value_ _at__tickStep_ _._ |
| virtual [**TickSetLabels**](structQAccelPlot_1_1TickSetLabels.md) | [**doFormatTicks**](#function-doformatticks) (const [**TickSet**](structQAccelPlot_1_1TickSet.md) & tickSet) const<br>_Subclass entry point for a whole tick set — returns its tick labels and unit text._  |
| virtual QString | [**doFormatValue**](#function-doformatvalue) (qreal value, qreal resolution, const [**TickSetFormat**](structQAccelPlot_1_1TickSetFormat.md) & tickSetFormat) const<br>_Subclass entry point for readouts — returns the text for_ _value_ _at__resolution_ _._ |
|  QString | [**formatTick**](#function-formattick) (qreal value, qreal tickStep) const<br>_Returns the label for a major tick at_ _value_ _with__tickStep_ _, the step its label resolves to._ |




## Detailed Description


Subclasses implement `doFormat()` to produce a display string for each tick value, and may override `doFormatTicks()` to label all visible major ticks at once and add unit text for the axis label. A `tickLabel` JavaScript callback overrides the formatting from QML.




**See also:** [**NumericTickLabelFormatter**](classQAccelPlot_1_1NumericTickLabelFormatter.md), [**UnitTickLabelFormatter**](classQAccelPlot_1_1UnitTickLabelFormatter.md), [**DateTimeTickLabelFormatter**](classQAccelPlot_1_1DateTimeTickLabelFormatter.md), [**TextTickLabelFormatter**](classQAccelPlot_1_1TextTickLabelFormatter.md) 



    
## Public Properties Documentation





### property decimals {#property-decimals-12}

_Number of decimal places of the tick labels, counted in the displayed unit. Default: automatic, matched to the tick step._ 
```C++
int QAccelPlot::TickLabelFormatter::decimals;
```



With `UnitTickLabelFormatter` the decimals count in the prefixed unit: `2` gives "12.35 mm". Honored by `NumericTickLabelFormatter` and `UnitTickLabelFormatter`. Ignored by `DateTimeTickLabelFormatter`, `TextTickLabelFormatter`, a `tickLabel` callback, powers of ten on a logarithmic axis, and `Axis.formatValue()` readouts such as the crosshair, tooltips, and the inspector.


Reads `-1` while automatic. Assign `undefined` to restore automatic decimals. 


        

<hr>




### property tickLabel {#property-ticklabel-12}

_Optional JavaScript callback_ `function(value, tickStep)` _that overrides_`doFormat()` _._
```C++
QML_ANONYMOUSQJSValue QAccelPlot::TickLabelFormatter::tickLabel;
```



With bound ticks, `tickStep` may be finer than the round-tick step; see `TickSet::bounds`. 


        

<hr>
## Public Signals Documentation





### signal decimalsChanged {#signal-decimalschanged}

_Emitted when the decimals property changes._ 
```C++
void QAccelPlot::TickLabelFormatter::decimalsChanged;
```




<hr>




### signal formatChanged {#signal-formatchanged}

_Emitted whenever a property that affects formatted output changes._ 
```C++
void QAccelPlot::TickLabelFormatter::formatChanged;
```




<hr>




### signal tickLabelChanged {#signal-ticklabelchanged}

_Emitted when the tickLabel property changes._ 
```C++
void QAccelPlot::TickLabelFormatter::tickLabelChanged;
```




<hr>
## Public Functions Documentation





### function TickLabelFormatter {#function-ticklabelformatter}

_Constructs a_ [_**TickLabelFormatter**_](classQAccelPlot_1_1TickLabelFormatter.md) _with the given__parent_ _._
```C++
explicit QAccelPlot::TickLabelFormatter::TickLabelFormatter (
    QObject * parent=nullptr
) 
```




<hr>




### function decimals {#function-decimals-22}

_Returns the number of decimal places of the tick labels, or_ `-1` _while automatic._
```C++
int QAccelPlot::TickLabelFormatter::decimals () const
```




<hr>




### function format {#function-format}

_Returns the display string for_ _value_ _at the given__tickStep_ _._
```C++
QString QAccelPlot::TickLabelFormatter::format (
    qreal value,
    qreal tickStep
) const
```



Calls the `tickLabel` JS callback if set; otherwise delegates to `doFormat()`. 


        

<hr>




### function formatLogTick {#function-formatlogtick}

_Returns the display string for a major tick at_ _value_ _on a logarithmic axis._
```C++
QString QAccelPlot::TickLabelFormatter::formatLogTick (
    qreal value
) const
```



Log-scale ticks have no single step, so the `tickLabel` JS callback receives _value_ as its `tickStep`. Without a callback this delegates to `doFormatLogTick()`. 


        

<hr>




### function formatTicks {#function-formatticks}

_Returns the tick labels and unit text for the visible major ticks in_ _tickSet_ _._
```C++
TickSetLabels QAccelPlot::TickLabelFormatter::formatTicks (
    const TickSet & tickSet
) const
```



Delegates to `doFormatTicks()`. The result has exactly one label per tick value: missing labels are empty and extra ones are dropped. Called on the GUI thread, once per tick computation. The formatter may be shared by several axes, so anything decided for one tick set belongs in the result, not in the formatter. 


        

<hr>




### function formatValue {#function-formatvalue}

_Returns the readout text for_ _value_ _, resolved to__resolution_ _, following__tickSetFormat_ _._
```C++
QString QAccelPlot::TickLabelFormatter::formatValue (
    qreal value,
    qreal resolution,
    const TickSetFormat & tickSetFormat
) const
```



_tickSetFormat_ is what `formatTicks()` returned for the axis's latest tick set. Delegates to `doFormatValue()`. Used for tooltips, the crosshair, and inspector rows. 


        

<hr>




### function minimumTickStep {#function-minimumtickstep}

_Returns the smallest major tick step a linear axis may use with this formatter._ 
```C++
virtual qreal QAccelPlot::TickLabelFormatter::minimumTickStep () const
```



The axis raises a smaller "nice" step to this value. The default is `0`, no minimum. Called from the scene graph sync as well as the GUI thread, so overrides must not call into QML. 


        

<hr>




### function resetDecimals {#function-resetdecimals}

_Restores automatic decimals, matched to the tick step._ 
```C++
void QAccelPlot::TickLabelFormatter::resetDecimals () 
```




<hr>




### function setDecimals {#function-setdecimals}

_Sets the number of decimal places of the tick labels to_ _decimals_ _._
```C++
void QAccelPlot::TickLabelFormatter::setDecimals (
    int decimals
) 
```




<hr>




### function setTickLabel {#function-setticklabel}

_Sets the JavaScript override callback to_ _tickLabel_ _._
```C++
void QAccelPlot::TickLabelFormatter::setTickLabel (
    const QJSValue & tickLabel
) 
```




<hr>




### function tickLabel {#function-ticklabel-22}

_Returns the optional JavaScript override callback._ 
```C++
QJSValue QAccelPlot::TickLabelFormatter::tickLabel () const
```




<hr>




### function tickValues {#function-tickvalues}

_Returns the values that get ticks on a linear axis showing the range in_ _request_ _._
```C++
virtual std::optional< AxisTickValues > QAccelPlot::TickLabelFormatter::tickValues (
    const TickRequest & request
) const
```



Override when round numbers are not round in the unit the labels show. Return visible values in ascending order and a positive `AxisTickValues::step`. The default is `std::nullopt:` the axis uses steps of 1, 2, 5 x 10^n, no finer than `minimumTickStep()`, which an override applies itself. Called from the scene graph sync as well as the GUI thread, so overrides must not call into QML. 


        

<hr>
## Protected Functions Documentation





### function doFormat {#function-doformat}

_Subclass entry point — returns the formatted label for_ _value_ _._
```C++
virtual QString QAccelPlot::TickLabelFormatter::doFormat (
    qreal value,
    qreal tickStep
) const = 0
```




<hr>




### function doFormatLogTick {#function-doformatlogtick}

_Subclass entry point for log-scale major ticks — returns the label for_ _value_ _._
```C++
virtual QString QAccelPlot::TickLabelFormatter::doFormatLogTick (
    qreal value
) const
```



The default implementation returns `doFormat(value, value)`, using the tick's own magnitude as a proxy for the precision it needs. 


        

<hr>




### function doFormatTick {#function-doformattick}

_Subclass entry point for a major tick label — returns the label for_ _value_ _at__tickStep_ _._
```C++
virtual QString QAccelPlot::TickLabelFormatter::doFormatTick (
    qreal value,
    qreal tickStep
) const
```



Override to honor `decimals()`. The default implementation returns `doFormat(value, tickStep)`. 


        

<hr>




### function doFormatTicks {#function-doformatticks}

_Subclass entry point for a whole tick set — returns its tick labels and unit text._ 
```C++
virtual TickSetLabels QAccelPlot::TickLabelFormatter::doFormatTicks (
    const TickSet & tickSet
) const
```



Override to decide something once for all visible major ticks, such as a shared unit prefix. The default implementation labels each tick with `formatTick()` at the step described in `TickSet::bounds`, or `formatLogTick()` when `TickSet::isPowerOfTen()`, and returns no unit text. 


        

<hr>




### function doFormatValue {#function-doformatvalue}

_Subclass entry point for readouts — returns the text for_ _value_ _at__resolution_ _._
```C++
virtual QString QAccelPlot::TickLabelFormatter::doFormatValue (
    qreal value,
    qreal resolution,
    const TickSetFormat & tickSetFormat
) const
```



The default implementation returns `format(value, resolution)` and ignores _tickSetFormat_. 


        

<hr>




### function formatTick {#function-formattick}

_Returns the label for a major tick at_ _value_ _with__tickStep_ _, the step its label resolves to._
```C++
QString QAccelPlot::TickLabelFormatter::formatTick (
    qreal value,
    qreal tickStep
) const
```



Labels every major tick except a power of ten on a logarithmic axis, which `formatLogTick()` labels.


Calls the `tickLabel` JS callback if set; otherwise delegates to `doFormatTick()`. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/formatters/TickLabelFormatter.hpp`











# Class QAccelPlot::DateTimeTickLabelFormatter



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**DateTimeTickLabelFormatter**](classQAccelPlot_1_1DateTimeTickLabelFormatter.md)



_A tick label formatter that displays tick values as formatted date/time strings._ [More...](#detailed-description)

* `#include <DateTimeTickLabelFormatter.hpp>`



Inherits the following classes: [QAccelPlot::TickLabelFormatter](classQAccelPlot_1_1TickLabelFormatter.md)




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1DateTimeTickLabelFormatter["QAccelPlot::DateTimeTickLabelFormatter"]

  classQAccelPlot_1_1TickLabelFormatter["QAccelPlot::TickLabelFormatter"]
  classQAccelPlot_1_1TickLabelFormatter --> classQAccelPlot_1_1DateTimeTickLabelFormatter
  click classQAccelPlot_1_1TickLabelFormatter "../classQAccelPlot_1_1TickLabelFormatter/" "Open QAccelPlot::TickLabelFormatter"

  external_base_classQAccelPlot_1_1TickLabelFormatter_1["QObject"]
  external_base_classQAccelPlot_1_1TickLabelFormatter_1 --> classQAccelPlot_1_1TickLabelFormatter

```




































## Public Properties

| Type | Name |
| ---: | :--- |
| property QString | [**dateTimeFormat**](classQAccelPlot_1_1DateTimeTickLabelFormatter.md#property-datetimeformat-12)  <br>_The QDateTime format string used to render each tick label. Default:_ `"yyyy-MM-dd HH:mm:ss"` _._ |


## Public Properties inherited from QAccelPlot::TickLabelFormatter

See [QAccelPlot::TickLabelFormatter](classQAccelPlot_1_1TickLabelFormatter.md)

| Type | Name |
| ---: | :--- |
| property int | [**decimals**](classQAccelPlot_1_1TickLabelFormatter.md#property-decimals-12)  <br>_Number of decimal places of the tick labels, counted in the displayed unit. Default: automatic, matched to the tick step._  |
| property QML\_ANONYMOUSQJSValue | [**tickLabel**](classQAccelPlot_1_1TickLabelFormatter.md#property-ticklabel-12)  <br>_Optional JavaScript callback_ `function(value, tickStep)` _that overrides_`doFormat()` _._ |






## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**dateTimeFormatChanged**](classQAccelPlot_1_1DateTimeTickLabelFormatter.md#signal-datetimeformatchanged)  <br>_Emitted when the dateTimeFormat property changes._  |


## Public Signals inherited from QAccelPlot::TickLabelFormatter

See [QAccelPlot::TickLabelFormatter](classQAccelPlot_1_1TickLabelFormatter.md)

| Type | Name |
| ---: | :--- |
| signal void | [**decimalsChanged**](classQAccelPlot_1_1TickLabelFormatter.md#signal-decimalschanged)  <br>_Emitted when the decimals property changes._  |
| signal void | [**formatChanged**](classQAccelPlot_1_1TickLabelFormatter.md#signal-formatchanged)  <br>_Emitted whenever a property that affects formatted output changes._  |
| signal void | [**tickLabelChanged**](classQAccelPlot_1_1TickLabelFormatter.md#signal-ticklabelchanged)  <br>_Emitted when the tickLabel property changes._  |






## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**DateTimeTickLabelFormatter**](#function-datetimeticklabelformatter) (QObject \* parent=nullptr) <br>_Constructs a_ [_**DateTimeTickLabelFormatter**_](classQAccelPlot_1_1DateTimeTickLabelFormatter.md) _with the given__parent_ _._ |
|  QString | [**dateTimeFormat**](#function-datetimeformat-22) () const<br>_Returns the current date/time format string._  |
| virtual qreal | [**minimumTickStep**](#function-minimumtickstep) () override const<br>_Returns the smallest unit_ `dateTimeFormat` _shows, in milliseconds._ |
|  void | [**setDateTimeFormat**](#function-setdatetimeformat) (const QString & format) <br>_Sets the date/time format string to_ _format_ _._ |
| virtual std::optional&lt; [**AxisTickValues**](structQAccelPlot_1_1AxisTickValues.md) &gt; | [**tickValues**](#function-tickvalues) (const [**TickRequest**](structQAccelPlot_1_1TickRequest.md) & request) override const<br>_Returns the round local clock times and calendar dates that get ticks in the range of_ _request_ _._ |


## Public Functions inherited from QAccelPlot::TickLabelFormatter

See [QAccelPlot::TickLabelFormatter](classQAccelPlot_1_1TickLabelFormatter.md)

| Type | Name |
| ---: | :--- |
|   | [**TickLabelFormatter**](classQAccelPlot_1_1TickLabelFormatter.md#function-ticklabelformatter) (QObject \* parent=nullptr) <br>_Constructs an_ [_**TickLabelFormatter**_](classQAccelPlot_1_1TickLabelFormatter.md) _with the given__parent_ _._ |
|  int | [**decimals**](classQAccelPlot_1_1TickLabelFormatter.md#function-decimals-22) () const<br>_Returns the number of decimal places of the tick labels, or_ `-1` _while automatic._ |
|  QString | [**format**](classQAccelPlot_1_1TickLabelFormatter.md#function-format) (qreal value, qreal tickStep) const<br>_Returns the display string for_ _value_ _at the given__tickStep_ _._ |
|  QString | [**formatLogTick**](classQAccelPlot_1_1TickLabelFormatter.md#function-formatlogtick) (qreal value) const<br>_Returns the display string for a major tick at_ _value_ _on a logarithmic axis._ |
|  [**TickSetLabels**](structQAccelPlot_1_1TickSetLabels.md) | [**formatTicks**](classQAccelPlot_1_1TickLabelFormatter.md#function-formatticks) (const [**TickSet**](structQAccelPlot_1_1TickSet.md) & tickSet) const<br>_Returns the tick labels and unit text for the visible major ticks in_ _tickSet_ _._ |
|  QString | [**formatValue**](classQAccelPlot_1_1TickLabelFormatter.md#function-formatvalue) (qreal value, qreal resolution, const [**TickSetFormat**](structQAccelPlot_1_1TickSetFormat.md) & tickSetFormat) const<br>_Returns the readout text for_ _value_ _, resolved to__resolution_ _, following__tickSetFormat_ _._ |
| virtual qreal | [**minimumTickStep**](classQAccelPlot_1_1TickLabelFormatter.md#function-minimumtickstep) () const<br>_Returns the smallest major tick step a linear axis may use with this formatter._  |
|  void | [**resetDecimals**](classQAccelPlot_1_1TickLabelFormatter.md#function-resetdecimals) () <br>_Restores automatic decimals, matched to the tick step._  |
|  void | [**setDecimals**](classQAccelPlot_1_1TickLabelFormatter.md#function-setdecimals) (int decimals) <br>_Sets the number of decimal places of the tick labels to_ _decimals_ _._ |
|  void | [**setTickLabel**](classQAccelPlot_1_1TickLabelFormatter.md#function-setticklabel) (const QJSValue & tickLabel) <br>_Sets the JavaScript override callback to_ _tickLabel_ _._ |
|  QJSValue | [**tickLabel**](classQAccelPlot_1_1TickLabelFormatter.md#function-ticklabel-22) () const<br>_Returns the optional JavaScript override callback._  |
| virtual std::optional&lt; [**AxisTickValues**](structQAccelPlot_1_1AxisTickValues.md) &gt; | [**tickValues**](classQAccelPlot_1_1TickLabelFormatter.md#function-tickvalues) (const [**TickRequest**](structQAccelPlot_1_1TickRequest.md) & request) const<br>_Returns the values that get ticks on a linear axis showing the range in_ _request_ _._ |














































## Protected Functions

| Type | Name |
| ---: | :--- |
| virtual QString | [**doFormat**](#function-doformat) (qreal value, qreal tickStep) override const<br>_Returns a date/time string for_ _value_ _(milliseconds since epoch)._ |


## Protected Functions inherited from QAccelPlot::TickLabelFormatter

See [QAccelPlot::TickLabelFormatter](classQAccelPlot_1_1TickLabelFormatter.md)

| Type | Name |
| ---: | :--- |
| virtual QString | [**doFormat**](classQAccelPlot_1_1TickLabelFormatter.md#function-doformat) (qreal value, qreal tickStep) const = 0<br>_Subclass entry point — returns the formatted label for_ _value_ _._ |
| virtual QString | [**doFormatLogTick**](classQAccelPlot_1_1TickLabelFormatter.md#function-doformatlogtick) (qreal value) const<br>_Subclass entry point for log-scale major ticks — returns the label for_ _value_ _._ |
| virtual QString | [**doFormatTick**](classQAccelPlot_1_1TickLabelFormatter.md#function-doformattick) (qreal value, qreal tickStep) const<br>_Subclass entry point for a major tick label — returns the label for_ _value_ _at__tickStep_ _._ |
| virtual [**TickSetLabels**](structQAccelPlot_1_1TickSetLabels.md) | [**doFormatTicks**](classQAccelPlot_1_1TickLabelFormatter.md#function-doformatticks) (const [**TickSet**](structQAccelPlot_1_1TickSet.md) & tickSet) const<br>_Subclass entry point for a whole tick set — returns its tick labels and unit text._  |
| virtual QString | [**doFormatValue**](classQAccelPlot_1_1TickLabelFormatter.md#function-doformatvalue) (qreal value, qreal resolution, const [**TickSetFormat**](structQAccelPlot_1_1TickSetFormat.md) & tickSetFormat) const<br>_Subclass entry point for readouts — returns the text for_ _value_ _at__resolution_ _._ |
|  QString | [**formatTick**](classQAccelPlot_1_1TickLabelFormatter.md#function-formattick) (qreal value, qreal tickStep) const<br>_Returns the label for a major tick at_ _value_ _with__tickStep_ _, the step its label resolves to._ |






## Detailed Description


Tick values are interpreted as milliseconds since the Unix epoch (1970-01-01T00:00:00 UTC) and shown in local time. Nonfinite values and values outside the qint64 millisecond range produce an empty label.


Ticks sit at round local clock times and calendar dates, such as every 15 minutes, 6 hours, Monday, or 3 months. They are never closer than the smallest unit `dateTimeFormat` shows, so an axis zoomed in further may have no tick in view. A `tickLabel` callback lifts this minimum; its `tickStep` argument, which counts 30 days per month and 365 per year, tells which format suits the zoom level.




**See also:** [**NumericTickLabelFormatter**](classQAccelPlot_1_1NumericTickLabelFormatter.md), [**TickLabelFormatter**](classQAccelPlot_1_1TickLabelFormatter.md) 



    
## Public Properties Documentation





### property dateTimeFormat {#property-datetimeformat-12}

_The QDateTime format string used to render each tick label. Default:_ `"yyyy-MM-dd HH:mm:ss"` _._
```C++
QString QAccelPlot::DateTimeTickLabelFormatter::dateTimeFormat;
```




<hr>
## Public Signals Documentation





### signal dateTimeFormatChanged {#signal-datetimeformatchanged}

_Emitted when the dateTimeFormat property changes._ 
```C++
void QAccelPlot::DateTimeTickLabelFormatter::dateTimeFormatChanged;
```




<hr>
## Public Functions Documentation





### function DateTimeTickLabelFormatter {#function-datetimeticklabelformatter}

_Constructs a_ [_**DateTimeTickLabelFormatter**_](classQAccelPlot_1_1DateTimeTickLabelFormatter.md) _with the given__parent_ _._
```C++
explicit QAccelPlot::DateTimeTickLabelFormatter::DateTimeTickLabelFormatter (
    QObject * parent=nullptr
) 
```




<hr>




### function dateTimeFormat {#function-datetimeformat-22}

_Returns the current date/time format string._ 
```C++
QString QAccelPlot::DateTimeTickLabelFormatter::dateTimeFormat () const
```




<hr>




### function minimumTickStep {#function-minimumtickstep}

_Returns the smallest unit_ `dateTimeFormat` _shows, in milliseconds._
```C++
virtual qreal QAccelPlot::DateTimeTickLabelFormatter::minimumTickStep () override const
```



Returns `0` for a format without a date or time, and while a `tickLabel` callback is set. A subclass that labels ticks without using `dateTimeFormat` should override it. 


        
Implements [*QAccelPlot::TickLabelFormatter::minimumTickStep*](classQAccelPlot_1_1TickLabelFormatter.md#function-minimumtickstep)


<hr>




### function setDateTimeFormat {#function-setdatetimeformat}

_Sets the date/time format string to_ _format_ _._
```C++
void QAccelPlot::DateTimeTickLabelFormatter::setDateTimeFormat (
    const QString & format
) 
```




<hr>




### function tickValues {#function-tickvalues}

_Returns the round local clock times and calendar dates that get ticks in the range of_ _request_ _._
```C++
virtual std::optional< AxisTickValues > QAccelPlot::DateTimeTickLabelFormatter::tickValues (
    const TickRequest & request
) override const
```



The step is no finer than `minimumTickStep()` and counts 30 days per month and 365 per year. Returns `std::nullopt` for a range beyond 100 million days from the epoch. 


        
Implements [*QAccelPlot::TickLabelFormatter::tickValues*](classQAccelPlot_1_1TickLabelFormatter.md#function-tickvalues)


<hr>
## Protected Functions Documentation





### function doFormat {#function-doformat}

_Returns a date/time string for_ _value_ _(milliseconds since epoch)._
```C++
virtual QString QAccelPlot::DateTimeTickLabelFormatter::doFormat (
    qreal value,
    qreal tickStep
) override const
```



Implements [*QAccelPlot::TickLabelFormatter::doFormat*](classQAccelPlot_1_1TickLabelFormatter.md#function-doformat)


<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/formatters/DateTimeTickLabelFormatter.hpp`


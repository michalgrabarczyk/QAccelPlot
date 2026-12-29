








# Class QAccelPlot::Internal::CoordinateReader



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**CoordinateReader**](classQAccelPlot_1_1Internal_1_1CoordinateReader.md)



_Reads the coordinates in a QML list of data points, and logs a warning for the first unreadable one._ [More...](#detailed-description)

* `#include <CoordinateReader.hpp>`







































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**CoordinateReader**](#function-coordinatereader) (const char \* seriesName) <br>_Constructs a reader whose warning starts with_ _seriesName_ _._ |
|  double | [**read**](#function-read) (const QVariant & value, const QString & key, qsizetype index, double missing) <br>_Returns coordinate_ _key_ _of data point__index_ _as a double._ |
|  double | [**readRequired**](#function-readrequired) (const QVariant & value, const QString & key, qsizetype index) <br>_Returns coordinate_ _key_ _of data point__index_ _like_`read()` _, but an unset__value_ _is unreadable._ |
|  void | [**warnUnreadableDataPoint**](#function-warnunreadabledatapoint) (const QVariant & value, qsizetype index) <br>_Logs the warning for data point_ _index_ _, whose__value_ _holds no coordinates._ |




























## Detailed Description


Use one reader per list. 


    
## Public Functions Documentation





### function CoordinateReader {#function-coordinatereader}

_Constructs a reader whose warning starts with_ _seriesName_ _._
```C++
explicit QAccelPlot::Internal::CoordinateReader::CoordinateReader (
    const char * seriesName
) 
```




<hr>




### function read {#function-read}

_Returns coordinate_ _key_ _of data point__index_ _as a double._
```C++
double QAccelPlot::Internal::CoordinateReader::read (
    const QVariant & value,
    const QString & key,
    qsizetype index,
    double missing
) 
```



A date is its milliseconds since the Unix epoch. An unset or null _value_ is _missing_. Any other _value_ that is not a number is NaN. 


        

<hr>




### function readRequired {#function-readrequired}

_Returns coordinate_ _key_ _of data point__index_ _like_`read()` _, but an unset__value_ _is unreadable._
```C++
double QAccelPlot::Internal::CoordinateReader::readRequired (
    const QVariant & value,
    const QString & key,
    qsizetype index
) 
```



A null _value_ is NaN. 


        

<hr>




### function warnUnreadableDataPoint {#function-warnunreadabledatapoint}

_Logs the warning for data point_ _index_ _, whose__value_ _holds no coordinates._
```C++
void QAccelPlot::Internal::CoordinateReader::warnUnreadableDataPoint (
    const QVariant & value,
    qsizetype index
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/internal/CoordinateReader.hpp`


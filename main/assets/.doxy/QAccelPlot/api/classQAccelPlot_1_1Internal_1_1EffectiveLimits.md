








# Class QAccelPlot::Internal::EffectiveLimits



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**EffectiveLimits**](classQAccelPlot_1_1Internal_1_1EffectiveLimits.md)



_The limits of an axis as they act on its viewport range, resolved once from the bounds, the smallest span, and the scale._ [More...](#detailed-description)

* `#include <EffectiveLimits.hpp>`







































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**EffectiveLimits**](#function-effectivelimits-13) () = default<br>_Constructs limits that leave every viewport range unchanged._  |
|   | [**EffectiveLimits**](#function-effectivelimits-23) (double lowerBound, double upperBound, double minSpan, bool logScale) <br>_Resolves the bounds_ _lowerBound_ _and__upperBound_ _and the smallest span__minSpan_ _of an axis with__logScale_ _; a NaN__minSpan_ _is unset._ |
|   | [**EffectiveLimits**](#function-effectivelimits-33) (const [**Axis**](classQAccelPlot_1_1Axis.md) \* axis) <br>_Resolves the_ `limits` _of__axis_ _for its scale._ |
|  double | [**dataLength**](#function-datalength) () const<br>_Returns how many data units_ `interval()` _spans, or infinity when an end is unlimited._ |
|  [**Range**](structQAccelPlot_1_1Range.md) | [**interval**](#function-interval) () const<br>_Returns the interval the viewport range must stay inside, never reversed; a NaN end is unlimited._  |
|  [**Range**](structQAccelPlot_1_1Range.md) | [**limited**](#function-limited) (const [**Range**](structQAccelPlot_1_1Range.md) & viewport, double fixedRatio=kCenterRatio) const<br>_Returns_ _viewport_ _kept inside the limits, pinned to_`interval()` _by equal bounds._ |
|  [**Range**](structQAccelPlot_1_1Range.md) | [**shiftedInside**](#function-shiftedinside) (const [**Range**](structQAccelPlot_1_1Range.md) & viewport) const<br>_Returns_ _viewport_ _kept inside_`interval()` _, which equal bounds don't pin it to._ |
|  [**Range**](structQAccelPlot_1_1Range.md) | [**widened**](#function-widened) (const [**Range**](structQAccelPlot_1_1Range.md) & viewport, double fixedRatio) const<br>_Returns_ _viewport_ _widened to the smallest span around the value at__fixedRatio_ _along it._ |




























## Detailed Description


A bound is ineffective while it is unset (NaN) or, on a log scale, at or below zero. Inverted bounds (see `areInvertedBounds()`) make both ineffective. Equal bounds pin the viewport range to the range `dataFitRange()` fits to that value. 


    
## Public Functions Documentation





### function EffectiveLimits {#function-effectivelimits-13}

_Constructs limits that leave every viewport range unchanged._ 
```C++
QAccelPlot::Internal::EffectiveLimits::EffectiveLimits () = default
```




<hr>




### function EffectiveLimits {#function-effectivelimits-23}

_Resolves the bounds_ _lowerBound_ _and__upperBound_ _and the smallest span__minSpan_ _of an axis with__logScale_ _; a NaN__minSpan_ _is unset._
```C++
QAccelPlot::Internal::EffectiveLimits::EffectiveLimits (
    double lowerBound,
    double upperBound,
    double minSpan,
    bool logScale
) 
```




<hr>




### function EffectiveLimits {#function-effectivelimits-33}

_Resolves the_ `limits` _of__axis_ _for its scale._
```C++
explicit QAccelPlot::Internal::EffectiveLimits::EffectiveLimits (
    const Axis * axis
) 
```




<hr>




### function dataLength {#function-datalength}

_Returns how many data units_ `interval()` _spans, or infinity when an end is unlimited._
```C++
double QAccelPlot::Internal::EffectiveLimits::dataLength () const
```




<hr>




### function interval {#function-interval}

_Returns the interval the viewport range must stay inside, never reversed; a NaN end is unlimited._ 
```C++
Range QAccelPlot::Internal::EffectiveLimits::interval () const
```



Equal bounds give the range the viewport range is pinned to. 


        

<hr>




### function limited {#function-limited}

_Returns_ _viewport_ _kept inside the limits, pinned to_`interval()` _by equal bounds._
```C++
Range QAccelPlot::Internal::EffectiveLimits::limited (
    const Range & viewport,
    double fixedRatio=kCenterRatio
) const
```



Otherwise widened to the smallest span around the value at _fixedRatio_ along it (see `widened()`), then shifted inside as `shiftedInside()`. The bounds win: when the smallest span is at least `dataLength()`, returns `interval()`. On a log scale, a range shifted down to the upper bound is widened again from it. 


        

<hr>




### function shiftedInside {#function-shiftedinside}

_Returns_ _viewport_ _kept inside_`interval()` _, which equal bounds don't pin it to._
```C++
Range QAccelPlot::Internal::EffectiveLimits::shiftedInside (
    const Range & viewport
) const
```



A viewport range whose span fits within the interval keeps its span and is shifted inside it; one whose span exceeds the interval becomes the interval. Spans are measured in `log10` space on a log scale. A viewport range that is not finite or, on a log scale, not positive is unchanged. Keeps the direction of a reversed range. 


        

<hr>




### function widened {#function-widened}

_Returns_ _viewport_ _widened to the smallest span around the value at__fixedRatio_ _along it._
```C++
Range QAccelPlot::Internal::EffectiveLimits::widened (
    const Range & viewport,
    double fixedRatio
) const
```



_fixedRatio_ is 0 at `min` and 1 at `max`. The span is measured in data units on every scale; on a log scale the range grows in `log10` space, so it stays positive. When no positive range keeps the fixed value at _fixedRatio_, the range grows from its smallest value instead. A range already as wide, not finite, or, on a log scale, not positive is unchanged. Keeps the direction of a reversed range. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/internal/EffectiveLimits.hpp`


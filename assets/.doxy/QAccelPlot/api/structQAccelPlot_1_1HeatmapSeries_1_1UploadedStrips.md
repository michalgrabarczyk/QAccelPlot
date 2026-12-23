








# Struct QAccelPlot::HeatmapSeries::UploadedStrips



[**ClassList**](annotated.md) **>** [**UploadedStrips**](structQAccelPlot_1_1HeatmapSeries_1_1UploadedStrips.md)



_Values the GPU texture holds, as a ring of strips._ 
























## Public Attributes

| Type | Name |
| ---: | :--- |
|  qint64 | [**end**](#variable-end)   = `{0}`<br>_Number after the last strip uploaded._  |
|  qint64 | [**first**](#variable-first)   = `{0}`<br>_Number of the strip at the start of the texture._  |
|  std::uint64\_t | [**revision**](#variable-revision)   = `{0}`<br>_The cells' revision; 0 before the first upload._  |
|  int | [**ringSize**](#variable-ringsize)   = `{1}`<br>_Strips the ring holds._  |












































## Public Attributes Documentation





### variable end {#variable-end}

_Number after the last strip uploaded._ 
```C++
qint64 QAccelPlot::HeatmapSeries::UploadedStrips::end;
```




<hr>




### variable first {#variable-first}

_Number of the strip at the start of the texture._ 
```C++
qint64 QAccelPlot::HeatmapSeries::UploadedStrips::first;
```




<hr>




### variable revision {#variable-revision}

_The cells' revision; 0 before the first upload._ 
```C++
std::uint64_t QAccelPlot::HeatmapSeries::UploadedStrips::revision;
```




<hr>




### variable ringSize {#variable-ringsize}

_Strips the ring holds._ 
```C++
int QAccelPlot::HeatmapSeries::UploadedStrips::ringSize;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/HeatmapSeries.hpp`


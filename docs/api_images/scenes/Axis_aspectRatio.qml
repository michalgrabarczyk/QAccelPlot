//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

Scene {
    component CircleSample: Sample {
        id: sample

        points: {
            const list = [];
            for (let i = 0; i <= 200; ++i) {
                const angle = 2 * Math.PI * i / 200;
                list.push(Qt.point(5 * Math.cos(angle), 5 * Math.sin(angle)));
            }
            return list;
        }
        xAxis.viewportMin: -6
        xAxis.viewportMax: 6
        yAxis.viewportMin: -6
        yAxis.viewportMax: 6
        xAxis.aspectAxis: sample.yAxis
    }

    CircleSample {
        caption: "xAxis.aspectRatio: 0.5"
        xAxis.aspectRatio: 0.5
    }
    CircleSample {
        caption: "xAxis.aspectRatio: 1"
    }
    CircleSample {
        caption: "xAxis.aspectRatio: 2"
        xAxis.aspectRatio: 2
    }
}

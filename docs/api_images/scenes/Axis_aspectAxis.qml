//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

Scene {
    component CircleSample: Sample {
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
    }

    CircleSample {
        caption: "xAxis.aspectAxis: null"
    }
    CircleSample {
        id: locked
        caption: "xAxis.aspectAxis: yAxis"
        xAxis.aspectAxis: locked.yAxis
    }
}

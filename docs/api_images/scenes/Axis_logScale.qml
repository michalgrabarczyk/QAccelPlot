//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

Scene {
    component ExponentialSample: Sample {
        points: {
            const list = [];
            for (let i = 0; i <= 200; ++i) {
                list.push(Qt.point(i / 20, Math.pow(10, i / 50)));
            }
            return list;
        }
        yAxis.viewportMin: 1
        yAxis.viewportMax: 10000
        yAxis.layoutSize: 50
    }

    ExponentialSample {
        caption: "yAxis.logScale: false"
    }
    ExponentialSample {
        caption: "yAxis.logScale: true"
        yAxis.logScale: true
    }
}

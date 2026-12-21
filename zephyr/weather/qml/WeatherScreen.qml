// MIT License - see LICENSE
import QtQuick 2.15

// The whole panel: the forecast, and over it the page that sets the location.
Rectangle {
    id: root
    width: 720
    height: 1280
    color: Weather.day ? "#eef3f8" : "#0d1626"

    // The letters that names of places may need, beside those of the program's own text: every font bakes them.
    property string letters: "ÀÁÂÃÄÅÆÇÈÉÊËÌÍÎÏÐÑÒÓÔÕÖØÙÚÛÜÝÞßàáâãäåæçèéêëìíîïðñòóôõöøùúûüýþÿ’"

    ForecastPage {
        width: 720
        height: 1280
        visible: !Weather.choosing
    }

    PlacePage {
        width: 720
        height: 1280
        visible: Weather.choosing
    }
}

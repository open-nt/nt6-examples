import QtQuick
import QtGraphs

// A GraphsView in the scheme and with the series colours of the page's pictures.
GraphsView {
    property bool dark: false
    property int colors: GraphsTheme.Theme.BlueSeries
    width: 440; height: 300
    theme: GraphsTheme {
        colorScheme: dark ? GraphsTheme.ColorScheme.Dark : GraphsTheme.ColorScheme.Light
        theme: colors
    }
}

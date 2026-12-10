import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Dialogs
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.plasmoid
import org.kpaul037.customsplash 1.0

PlasmoidItem {
    id: root
    property url selectedMediaUrl: ""

    SplashGenerator {
        id: generator
    }

    FileDialog {
        id: mediaDialog
        title: i18n("Select Splash Image or GIF")
        nameFilters: [
            i18n("Images & GIFs (*.png *.jpg *.jpeg *.gif *.webp)"),
            i18n("All files (*)")
        ]
        onAccepted: {
            root.selectedMediaUrl = selectedFile
        }
    }

    compactRepresentation: Kirigami.Icon {
        source: "preferences-desktop-theme-global"
        active: compactMouseArea.containsMouse

        MouseArea {
            id: compactMouseArea
            anchors.fill: parent
            hoverEnabled: true
            onClicked: root.expanded = !root.expanded
        }
    }

    fullRepresentation: ColumnLayout {
        Layout.preferredWidth: Kirigami.Units.gridUnit * 24
        Layout.preferredHeight: Kirigami.Units.gridUnit * 26
        spacing: Kirigami.Units.smallSpacing * 2

        Kirigami.Heading {
            text: i18n("Custom Splash Configurator")
            level: 3
        }

        QQC2.Label {
            text: i18n("Splash Package Name")
        }

        QQC2.TextField {
            id: splashNameField
            Layout.fillWidth: true
            placeholderText: i18n("e.g. sekiro or gran-turismo")
        }

        QQC2.Label {
            text: i18n("Theme Title (optional)")
        }

        QQC2.TextField {
            id: themeTitleField
            Layout.fillWidth: true
            placeholderText: i18n("Defaults to package name")
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: Kirigami.Units.smallSpacing

            QQC2.TextField {
                id: mediaPathField
                Layout.fillWidth: true
                readOnly: true
                placeholderText: i18n("Choose a .png, .jpg, or .gif file...")
                text: root.selectedMediaUrl.toString()
            }

            QQC2.Button {
                text: i18n("Browse...")
                onClicked: mediaDialog.open()
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumHeight: Kirigami.Units.gridUnit * 8
            color: "#0b0d12"
            border.color: Kirigami.Theme.highlightColor
            border.width: 1
            radius: 4

            AnimatedImage {
                id: mediaPreview
                anchors.fill: parent
                anchors.margins: Kirigami.Units.smallSpacing
                source: root.selectedMediaUrl
                fillMode: Image.PreserveAspectFit
                playing: true
                asynchronous: true
            }

            QQC2.Label {
                anchors.centerIn: parent
                visible: mediaPreview.status !== Image.Ready
                text: i18n("No media selected")
                color: "#a0a8b8"
            }
        }

        QQC2.Button {
            Layout.fillWidth: true
            text: i18n("Create Splash Package")
            highlighted: true
            onClicked: {
                const created = generator.createSplashPackage(
                    splashNameField.text,
                    root.selectedMediaUrl,
                    themeTitleField.text
                )
                if (created) {
                    splashNameField.text = ""
                    themeTitleField.text = ""
                }
            }
        }

        QQC2.Label {
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
            visible: generator.statusMessage.length > 0
            text: generator.statusMessage
            color: generator.lastError ? Kirigami.Theme.negativeTextColor : Kirigami.Theme.positiveTextColor
        }
    }
}
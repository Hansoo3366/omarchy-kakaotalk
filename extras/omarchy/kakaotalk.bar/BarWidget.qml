import QtQuick
import Quickshell
import Quickshell.Io
import qs.Commons
import qs.Commons as Commons
import qs.Ui

// The status file holds one line: "off", "on" (running, count unknown) or the
// unread count. omarchy-kakaotalk-status writes it.
BarWidget {
  id: root
  moduleName: "kakaotalk.bar"
  implicitWidth: button.implicitWidth
  implicitHeight: button.implicitHeight

  property string status: "off"
  readonly property bool running: status !== "off"
  readonly property int unread: /^[0-9]{1,6}$/.test(status) ? parseInt(status, 10) : 0
  readonly property string unreadLabel: unread > 999 ? "999+" : String(unread)

  Commons.Translations { id: strings; directory: Qt.resolvedUrl("i18n") }

  FileView {
    id: statusFile
    path: Quickshell.env("XDG_RUNTIME_DIR") + "/omarchy-kakaotalk-status"
    watchChanges: true
    printErrors: false
    onFileChanged: reload()
    onLoaded: root.status = String(text()).slice(0, 16).trim() || "off"
  }

  WidgetButton {
    id: button
    anchors.fill: parent
    bar: root.bar
    text: root.unread > 0 ? "󰭹" + (root.vertical ? "\n" : " ") + root.unreadLabel : "󰭹"
    dimmed: !root.running
    tooltipText: !root.running ? strings.t("off")
      : root.unread > 0 ? strings.tn("unread", root.unread).arg(Commons.I18n.formatNumber(root.unread))
      : strings.t("on")
    onPressed: root.bar.run("hyprctl eval 'kakaotalk_toggle()'")
  }
}

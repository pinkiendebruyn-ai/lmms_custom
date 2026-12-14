#ifndef LMMS_GUI_TRACK_INSPECTOR_WIDGET_H
#define LMMS_GUI_TRACK_INSPECTOR_WIDGET_H

#include <QWidget>

namespace lmms::gui
{
class TrackInspectorWidget : public QWidget
{
	Q_OBJECT
public:
	TrackInspectorWidget(QWidget* parent = nullptr) : QWidget(parent) {}
	static void inspectTrack(void* track) { (void)track; }
};
}
#endif

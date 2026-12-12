#ifndef LMMS_GUI_SESSION_VIEW_H
#define LMMS_GUI_SESSION_VIEW_H

#include <QWidget>

namespace lmms { class Song; }

namespace lmms::gui
{
class SessionView : public QWidget
{
	Q_OBJECT
public:
	SessionView(QWidget* parent = nullptr);
};
}
#endif

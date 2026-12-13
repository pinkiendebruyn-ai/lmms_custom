#ifndef LMMS_GUI_GLOBAL_MACRO_RACK_H
#define LMMS_GUI_GLOBAL_MACRO_RACK_H

#include <QWidget>

namespace lmms::gui
{
class GlobalMacroRack : public QWidget
{
	Q_OBJECT
public:
	GlobalMacroRack(QWidget* parent = nullptr) : QWidget(parent) {}
};
}
#endif

#ifndef LMMS_GUI_MOD_MATRIX_RACK_H
#define LMMS_GUI_MOD_MATRIX_RACK_H

#include <QWidget>

namespace lmms::gui
{
class ModMatrixRack : public QWidget
{
	Q_OBJECT
public:
	ModMatrixRack(QWidget* parent = nullptr) : QWidget(parent) {}
};
}
#endif

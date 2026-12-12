#ifndef LMMS_GUI_SUBTIGHTENER_CONTROL_DIALOG_H
#define LMMS_GUI_SUBTIGHTENER_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class MultiBandCompControls;

namespace gui
{

class MultiBandCompControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	MultiBandCompControlDialog(MultiBandCompControls* controls);
	~MultiBandCompControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_SUBTIGHTENER_CONTROL_DIALOG_H

#ifndef LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
#define LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class ModRackControls;

namespace gui
{

class ModRackControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	ModRackControlDialog(ModRackControls* controls);
	~ModRackControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

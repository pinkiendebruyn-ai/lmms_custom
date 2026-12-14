#ifndef LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
#define LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class PatcherRackControls;

namespace gui
{

class PatcherRackControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	PatcherRackControlDialog(PatcherRackControls* controls);
	~PatcherRackControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

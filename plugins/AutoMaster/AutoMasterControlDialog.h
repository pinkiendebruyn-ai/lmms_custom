#ifndef LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
#define LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class AutoMasterControls;

namespace gui
{

class AutoMasterControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	AutoMasterControlDialog(AutoMasterControls* controls);
	~AutoMasterControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

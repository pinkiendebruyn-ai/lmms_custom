#ifndef LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
#define LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class VocalTuneControls;

namespace gui
{

class VocalTuneControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	VocalTuneControlDialog(VocalTuneControls* controls);
	~VocalTuneControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

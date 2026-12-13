#ifndef LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
#define LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class ResonanceTamerControls;

namespace gui
{

class ResonanceTamerControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	ResonanceTamerControlDialog(ResonanceTamerControls* controls);
	~ResonanceTamerControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

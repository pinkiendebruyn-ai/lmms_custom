#ifndef LMMS_AMPCABSIM_CONTROL_DIALOG_H
#define LMMS_AMPCABSIM_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class AmpCabSimControls;

namespace gui
{

class AmpCabSimControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	AmpCabSimControlDialog(AmpCabSimControls* controls);
	~AmpCabSimControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_AmpCabSim_CONTROL_DIALOG_H

#ifndef LMMS_RESONANCETAMER_CONTROL_DIALOG_H
#define LMMS_RESONANCETAMER_CONTROL_DIALOG_H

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

#endif // LMMS_ResonanceTamer_CONTROL_DIALOG_H

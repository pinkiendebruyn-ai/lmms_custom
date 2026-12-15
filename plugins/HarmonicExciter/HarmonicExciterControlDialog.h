#ifndef LMMS_HARMONICEXCITER_CONTROL_DIALOG_H
#define LMMS_HARMONICEXCITER_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class HarmonicExciterControls;

namespace gui
{

class HarmonicExciterControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	HarmonicExciterControlDialog(HarmonicExciterControls* controls);
	~HarmonicExciterControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_HarmonicExciter_CONTROL_DIALOG_H

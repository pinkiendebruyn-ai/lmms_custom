#ifndef LMMS_TapeDelay_CONTROL_DIALOG_H
#define LMMS_TapeDelay_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class TapeDelayControls;

namespace gui
{

class TapeDelayControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	TapeDelayControlDialog(TapeDelayControls* controls);
	~TapeDelayControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_TapeDelay_CONTROL_DIALOG_H

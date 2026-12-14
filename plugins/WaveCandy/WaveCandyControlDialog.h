#ifndef LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
#define LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class WaveCandyControls;

namespace gui
{

class WaveCandyControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	WaveCandyControlDialog(WaveCandyControls* controls);
	~WaveCandyControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

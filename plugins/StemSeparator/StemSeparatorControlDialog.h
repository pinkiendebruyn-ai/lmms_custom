#ifndef LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
#define LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class StemSeparatorControls;

namespace gui
{

class StemSeparatorControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	StemSeparatorControlDialog(StemSeparatorControls* controls);
	~StemSeparatorControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

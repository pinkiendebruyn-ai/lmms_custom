#ifndef LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
#define LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class MidSideEQControls;

namespace gui
{

class MidSideEQControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	MidSideEQControlDialog(MidSideEQControls* controls);
	~MidSideEQControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

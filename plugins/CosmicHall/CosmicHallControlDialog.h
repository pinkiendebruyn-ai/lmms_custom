#ifndef LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
#define LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class CosmicHallControls;

namespace gui
{

class CosmicHallControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	CosmicHallControlDialog(CosmicHallControls* controls);
	~CosmicHallControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

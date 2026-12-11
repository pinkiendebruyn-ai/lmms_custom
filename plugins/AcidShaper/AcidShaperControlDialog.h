#ifndef LMMS_GUI_ACIDSHAPER_CONTROL_DIALOG_H
#define LMMS_GUI_ACIDSHAPER_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class AcidShaperControls;

namespace gui
{

class AcidShaperControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	AcidShaperControlDialog(AcidShaperControls* controls);
	~AcidShaperControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_ACIDSHAPER_CONTROL_DIALOG_H

#ifndef LMMS_GUI_SUBTIGHTENER_CONTROL_DIALOG_H
#define LMMS_GUI_SUBTIGHTENER_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class SubTightenerControls;

namespace gui
{

class SubTightenerControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	SubTightenerControlDialog(SubTightenerControls* controls);
	~SubTightenerControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_SUBTIGHTENER_CONTROL_DIALOG_H

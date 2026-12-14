#ifndef LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H
#define LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class VocoderProControls;

namespace gui
{

class VocoderProControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	VocoderProControlDialog(VocoderProControls* controls);
	~VocoderProControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_GUI_TAPEDELAY_CONTROL_DIALOG_H

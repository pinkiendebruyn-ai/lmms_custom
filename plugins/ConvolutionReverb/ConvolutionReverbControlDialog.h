#ifndef LMMS_ConvolutionReverb_CONTROL_DIALOG_H
#define LMMS_ConvolutionReverb_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class ConvolutionReverbControls;

namespace gui
{

class ConvolutionReverbControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	ConvolutionReverbControlDialog(ConvolutionReverbControls* controls);
	~ConvolutionReverbControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_ConvolutionReverb_CONTROL_DIALOG_H

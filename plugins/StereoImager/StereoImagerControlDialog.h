#ifndef LMMS_StereoImager_CONTROL_DIALOG_H
#define LMMS_StereoImager_CONTROL_DIALOG_H

#include "EffectControlDialog.h"

namespace lmms
{

class StereoImagerControls;

namespace gui
{

class StereoImagerControlDialog : public EffectControlDialog
{
	Q_OBJECT
public:
	StereoImagerControlDialog(StereoImagerControls* controls);
	~StereoImagerControlDialog() override = default;
};

} // namespace gui

} // namespace lmms

#endif // LMMS_StereoImager_CONTROL_DIALOG_H

#include "ModRackControlDialog.h"
#include "ModRackControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

ModRackControlDialog::ModRackControlDialog(ModRackControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Mode"), this);
	knob_0->setModel(&controls->m_modeModel);
	knob_0->setHintText(tr("Mode"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Rate (Hz)"), this);
	knob_1->setModel(&controls->m_rate_hzModel);
	knob_1->setHintText(tr("Rate (Hz)"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Depth"), this);
	knob_2->setModel(&controls->m_depthModel);
	knob_2->setHintText(tr("Depth"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Feedback"), this);
	knob_3->setModel(&controls->m_feedbackModel);
	knob_3->setHintText(tr("Feedback"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Stereo Phase"), this);
	knob_4->setModel(&controls->m_stereo_phaseModel);
	knob_4->setHintText(tr("Stereo Phase"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_5->setModel(&controls->m_mixModel);
	knob_5->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui

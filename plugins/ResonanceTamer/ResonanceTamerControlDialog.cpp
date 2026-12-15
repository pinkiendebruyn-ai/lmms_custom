#include "ResonanceTamerControlDialog.h"
#include "ResonanceTamerControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

ResonanceTamerControlDialog::ResonanceTamerControlDialog(ResonanceTamerControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Focus Mode"), this);
	knob_0->setModel(&controls->m_focus_modeModel);
	knob_0->setHintText(tr("Focus Mode"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Depth"), this);
	knob_1->setModel(&controls->m_depthModel);
	knob_1->setHintText(tr("Depth"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Thresh (dB)"), this);
	knob_2->setModel(&controls->m_thresh_dbModel);
	knob_2->setHintText(tr("Thresh (dB)"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Q Sharpness"), this);
	knob_3->setModel(&controls->m_q_sharpnessModel);
	knob_3->setHintText(tr("Q Sharpness"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Speed"), this);
	knob_4->setModel(&controls->m_speedModel);
	knob_4->setHintText(tr("Speed"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_5->setModel(&controls->m_mixModel);
	knob_5->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui

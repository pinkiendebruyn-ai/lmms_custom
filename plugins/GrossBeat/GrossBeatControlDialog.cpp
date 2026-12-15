#include "GrossBeatControlDialog.h"
#include "GrossBeatControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

GrossBeatControlDialog::GrossBeatControlDialog(GrossBeatControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Time Preset"), this);
	knob_0->setModel(&controls->m_time_presetModel);
	knob_0->setHintText(tr("Time Preset"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Gate Preset"), this);
	knob_1->setModel(&controls->m_gate_presetModel);
	knob_1->setHintText(tr("Gate Preset"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Time Amt"), this);
	knob_2->setModel(&controls->m_time_amtModel);
	knob_2->setHintText(tr("Time Amt"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Vol Amt"), this);
	knob_3->setModel(&controls->m_vol_amtModel);
	knob_3->setHintText(tr("Vol Amt"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Smooth (ms)"), this);
	knob_4->setModel(&controls->m_smooth_msModel);
	knob_4->setHintText(tr("Smooth (ms)"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_5->setModel(&controls->m_mixModel);
	knob_5->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui

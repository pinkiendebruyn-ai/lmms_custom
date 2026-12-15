#include "TapeDelayControlDialog.h"
#include "TapeDelayControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

TapeDelayControlDialog::TapeDelayControlDialog(TapeDelayControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Time L (ms)"), this);
	knob_0->setModel(&controls->m_time_lModel);
	knob_0->setHintText(tr("Time L (ms)"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Time R (ms)"), this);
	knob_1->setModel(&controls->m_time_rModel);
	knob_1->setHintText(tr("Time R (ms)"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Ping Pong"), this);
	knob_2->setModel(&controls->m_ping_pongModel);
	knob_2->setHintText(tr("Ping Pong"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Feedback"), this);
	knob_3->setModel(&controls->m_feedbackModel);
	knob_3->setHintText(tr("Feedback"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Flutter"), this);
	knob_4->setModel(&controls->m_flutterModel);
	knob_4->setHintText(tr("Flutter"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Tone (Hz)"), this);
	knob_5->setModel(&controls->m_tone_hzModel);
	knob_5->setHintText(tr("Tone (Hz)"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	auto knob_6 = new Knob(KnobType::Bright26, tr("Sat"), this);
	knob_6->setModel(&controls->m_satModel);
	knob_6->setHintText(tr("Sat"), "%");
	gridLayout->addWidget(knob_6, 1, 2, Qt::AlignHCenter);
	auto knob_7 = new Knob(KnobType::Bright26, tr("Freeze"), this);
	knob_7->setModel(&controls->m_freezeModel);
	knob_7->setHintText(tr("Freeze"), "%");
	gridLayout->addWidget(knob_7, 1, 3, Qt::AlignHCenter);
	auto knob_8 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_8->setModel(&controls->m_mixModel);
	knob_8->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_8, 2, 0, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui

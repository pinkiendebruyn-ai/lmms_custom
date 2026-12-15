#include "StemSeparatorControlDialog.h"
#include "StemSeparatorControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

StemSeparatorControlDialog::StemSeparatorControlDialog(StemSeparatorControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Bass Gain"), this);
	knob_0->setModel(&controls->m_bass_gainModel);
	knob_0->setHintText(tr("Bass Gain"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Vocal Gain"), this);
	knob_1->setModel(&controls->m_vocal_gainModel);
	knob_1->setHintText(tr("Vocal Gain"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Drums Gain"), this);
	knob_2->setModel(&controls->m_drums_gainModel);
	knob_2->setHintText(tr("Drums Gain"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Other Gain"), this);
	knob_3->setModel(&controls->m_other_gainModel);
	knob_3->setHintText(tr("Other Gain"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Xover (Hz)"), this);
	knob_4->setModel(&controls->m_xover_hzModel);
	knob_4->setHintText(tr("Xover (Hz)"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_5->setModel(&controls->m_mixModel);
	knob_5->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui

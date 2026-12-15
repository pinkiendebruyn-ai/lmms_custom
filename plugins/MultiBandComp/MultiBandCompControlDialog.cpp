#include "MultiBandCompControlDialog.h"
#include "MultiBandCompControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

MultiBandCompControlDialog::MultiBandCompControlDialog(MultiBandCompControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Low Xover (Hz)"), this);
	knob_0->setModel(&controls->m_low_xoverModel);
	knob_0->setHintText(tr("Low Xover (Hz)"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("High Xover (Hz)"), this);
	knob_1->setModel(&controls->m_high_xoverModel);
	knob_1->setHintText(tr("High Xover (Hz)"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Down Amt"), this);
	knob_2->setModel(&controls->m_down_amtModel);
	knob_2->setHintText(tr("Down Amt"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Up Amt"), this);
	knob_3->setModel(&controls->m_up_amtModel);
	knob_3->setHintText(tr("Up Amt"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Low Gain"), this);
	knob_4->setModel(&controls->m_low_gainModel);
	knob_4->setHintText(tr("Low Gain"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Mid Gain"), this);
	knob_5->setModel(&controls->m_mid_gainModel);
	knob_5->setHintText(tr("Mid Gain"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	auto knob_6 = new Knob(KnobType::Bright26, tr("High Gain"), this);
	knob_6->setModel(&controls->m_high_gainModel);
	knob_6->setHintText(tr("High Gain"), "%");
	gridLayout->addWidget(knob_6, 1, 2, Qt::AlignHCenter);
	auto knob_7 = new Knob(KnobType::Bright26, tr("Sidechain Ch"), this);
	knob_7->setModel(&controls->m_sidechain_chModel);
	knob_7->setHintText(tr("Sidechain Ch"), "%");
	gridLayout->addWidget(knob_7, 1, 3, Qt::AlignHCenter);
	auto knob_8 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_8->setModel(&controls->m_mixModel);
	knob_8->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_8, 2, 0, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui

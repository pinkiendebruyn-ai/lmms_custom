#include "HarmonicExciterControlDialog.h"
#include "HarmonicExciterControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

HarmonicExciterControlDialog::HarmonicExciterControlDialog(HarmonicExciterControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Air (Hz)"), this);
	knob_0->setModel(&controls->m_air_hzModel);
	knob_0->setHintText(tr("Air (Hz)"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Even Harm"), this);
	knob_1->setModel(&controls->m_even_harmModel);
	knob_1->setHintText(tr("Even Harm"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Odd Harm"), this);
	knob_2->setModel(&controls->m_odd_harmModel);
	knob_2->setHintText(tr("Odd Harm"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Sub Punch"), this);
	knob_3->setModel(&controls->m_sub_punchModel);
	knob_3->setHintText(tr("Sub Punch"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Air Width"), this);
	knob_4->setModel(&controls->m_air_widthModel);
	knob_4->setHintText(tr("Air Width"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_5->setModel(&controls->m_mixModel);
	knob_5->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui

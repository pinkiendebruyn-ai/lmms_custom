#include "GlitchTapeControlDialog.h"
#include "GlitchTapeControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

GlitchTapeControlDialog::GlitchTapeControlDialog(GlitchTapeControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Rate"), this);
	knob_0->setModel(&controls->m_rateModel);
	knob_0->setHintText(tr("Rate"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Brake"), this);
	knob_1->setModel(&controls->m_brakeModel);
	knob_1->setHintText(tr("Brake"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Brake Speed"), this);
	knob_2->setModel(&controls->m_brake_speedModel);
	knob_2->setHintText(tr("Brake Speed"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Crush"), this);
	knob_3->setModel(&controls->m_crushModel);
	knob_3->setHintText(tr("Crush"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Wow"), this);
	knob_4->setModel(&controls->m_wowModel);
	knob_4->setHintText(tr("Wow"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Flutter"), this);
	knob_5->setModel(&controls->m_flutterModel);
	knob_5->setHintText(tr("Flutter"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	auto knob_6 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_6->setModel(&controls->m_mixModel);
	knob_6->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_6, 1, 2, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui

#include "ConvolutionReverbControlDialog.h"
#include "ConvolutionReverbControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

ConvolutionReverbControlDialog::ConvolutionReverbControlDialog(ConvolutionReverbControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Mode"), this);
	knob_0->setModel(&controls->m_modeModel);
	knob_0->setHintText(tr("Mode"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Decay (s)"), this);
	knob_1->setModel(&controls->m_decayModel);
	knob_1->setHintText(tr("Decay (s)"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Predelay (s)"), this);
	knob_2->setModel(&controls->m_predelayModel);
	knob_2->setHintText(tr("Predelay (s)"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Damp"), this);
	knob_3->setModel(&controls->m_dampModel);
	knob_3->setHintText(tr("Damp"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Width"), this);
	knob_4->setModel(&controls->m_widthModel);
	knob_4->setHintText(tr("Width"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_5->setModel(&controls->m_mixModel);
	knob_5->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui

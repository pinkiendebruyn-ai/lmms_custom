#include "MasterStripControlDialog.h"
#include "MasterStripControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

MasterStripControlDialog::MasterStripControlDialog(MasterStripControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("HPF (Hz)"), this);
	knob_0->setModel(&controls->m_hpf_hzModel);
	knob_0->setHintText(tr("HPF (Hz)"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Tilt (dB)"), this);
	knob_1->setModel(&controls->m_tilt_dbModel);
	knob_1->setHintText(tr("Tilt (dB)"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Comp Threshold"), this);
	knob_2->setModel(&controls->m_comp_threshModel);
	knob_2->setHintText(tr("Comp Threshold"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Glue Ratio"), this);
	knob_3->setModel(&controls->m_glue_ratioModel);
	knob_3->setHintText(tr("Glue Ratio"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Sat Drive"), this);
	knob_4->setModel(&controls->m_sat_driveModel);
	knob_4->setHintText(tr("Sat Drive"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Ceiling"), this);
	knob_5->setModel(&controls->m_ceilingModel);
	knob_5->setHintText(tr("Ceiling"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui

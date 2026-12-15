#ifndef LMMS_ADDITIVEHARMONIC_H
#define LMMS_ADDITIVEHARMONIC_H

#include "Instrument.h"
#include "InstrumentView.h"
#include "AutomatableModel.h"

namespace lmms
{

namespace gui { class AdditiveHarmonicView; }

class NotePlayHandle;

class AdditiveHarmonic : public Instrument
{
	Q_OBJECT
public:
	AdditiveHarmonic(InstrumentTrack* _instrument_track);
	~AdditiveHarmonic() override = default;

	void playNote(NotePlayHandle* _n, SampleFrame* _working_buffer) override;
	void deleteNotePluginData(NotePlayHandle* _n) override {}

	void saveSettings(QDomDocument& doc, QDomElement& elem) override;
	void loadSettings(const QDomElement& elem) override;

	QString nodeName() const override { return "AdditiveHarmonic"; }

private:
	FloatModel m_volumeModel;
	FloatModel m_detuneModel;
	FloatModel m_widthModel;
	FloatModel m_cutoffModel;
	FloatModel m_resModel;
	FloatModel m_envAmtModel;
	FloatModel m_driveModel;
	FloatModel m_attackModel;
	FloatModel m_decayModel;
	FloatModel m_sustainModel;
	FloatModel m_releaseModel;

	gui::PluginView* instantiateView(QWidget* _parent) override;

	friend class gui::AdditiveHarmonicView;
};

namespace gui
{
class AdditiveHarmonicView : public InstrumentViewFixedSize
{
	Q_OBJECT
public:
	AdditiveHarmonicView(Instrument* _instrument, QWidget* _parent);
};
}

} // namespace lmms

#endif // LMMS_ADDITIVEHARMONIC_H

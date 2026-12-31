#ifndef LMMS_WAVEMORPH_H
#define LMMS_WAVEMORPH_H

#include "Instrument.h"
#include "InstrumentView.h"
#include "AutomatableModel.h"

namespace lmms
{

namespace gui { class WaveMorphView; }

class NotePlayHandle;

class WaveMorph : public Instrument
{
	Q_OBJECT
public:
	WaveMorph(InstrumentTrack* _instrument_track);
	~WaveMorph() override = default;

	void playNote(NotePlayHandle* _n, SampleFrame* _working_buffer) override;
	void deleteNotePluginData(NotePlayHandle* _n) override {}

	void saveSettings(QDomDocument& doc, QDomElement& elem) override;
	void loadSettings(const QDomElement& elem) override;

	QString nodeName() const override { return "WaveMorph"; }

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
	FloatModel m_morph_amtModel;

	gui::PluginView* instantiateView(QWidget* _parent) override;

	friend class gui::WaveMorphView;
};

namespace gui
{
class WaveMorphView : public InstrumentViewFixedSize
{
	Q_OBJECT
public:
	WaveMorphView(Instrument* _instrument, QWidget* _parent);
};
}

} // namespace lmms

#endif // LMMS_WAVEMORPH_H

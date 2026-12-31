#ifndef LMMS_DRUMSYNTHPRO_H
#define LMMS_DRUMSYNTHPRO_H

#include "Instrument.h"
#include "InstrumentView.h"
#include "AutomatableModel.h"

namespace lmms
{

namespace gui { class DrumSynthProView; }

class NotePlayHandle;

class DrumSynthPro : public Instrument
{
	Q_OBJECT
public:
	DrumSynthPro(InstrumentTrack* _instrument_track);
	~DrumSynthPro() override = default;

	void playNote(NotePlayHandle* _n, SampleFrame* _working_buffer) override;
	void deleteNotePluginData(NotePlayHandle* _n) override {}

	void saveSettings(QDomDocument& doc, QDomElement& elem) override;
	void loadSettings(const QDomElement& elem) override;

	QString nodeName() const override { return "DrumSynthPro"; }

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
	FloatModel m_tuneModel;
	FloatModel m_snapModel;

	gui::PluginView* instantiateView(QWidget* _parent) override;

	friend class gui::DrumSynthProView;
};

namespace gui
{
class DrumSynthProView : public InstrumentViewFixedSize
{
	Q_OBJECT
public:
	DrumSynthProView(Instrument* _instrument, QWidget* _parent);
};
}

} // namespace lmms

#endif // LMMS_DRUMSYNTHPRO_H

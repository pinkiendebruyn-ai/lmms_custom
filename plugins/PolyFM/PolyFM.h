#ifndef LMMS_POLYFM_H
#define LMMS_POLYFM_H

#include "Instrument.h"
#include "InstrumentView.h"
#include "AutomatableModel.h"

namespace lmms
{

namespace gui { class PolyFMView; }

class NotePlayHandle;

class PolyFM : public Instrument
{
	Q_OBJECT
public:
	PolyFM(InstrumentTrack* _instrument_track);
	~PolyFM() override = default;

	void playNote(NotePlayHandle* _n, SampleFrame* _working_buffer) override;
	void deleteNotePluginData(NotePlayHandle* _n) override {}

	void saveSettings(QDomDocument& doc, QDomElement& elem) override;
	void loadSettings(const QDomElement& elem) override;

	QString nodeName() const override { return "PolyFM"; }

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
	FloatModel m_mod_ratioModel;
	FloatModel m_mod_depthModel;

	gui::PluginView* instantiateView(QWidget* _parent) override;

	friend class gui::PolyFMView;
};

namespace gui
{
class PolyFMView : public InstrumentViewFixedSize
{
	Q_OBJECT
public:
	PolyFMView(Instrument* _instrument, QWidget* _parent);
};
}

} // namespace lmms

#endif // LMMS_POLYFM_H

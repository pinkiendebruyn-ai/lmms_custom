#ifndef LMMS_BASS808_H
#define LMMS_BASS808_H

#include "Instrument.h"
#include "InstrumentView.h"
#include "AutomatableModel.h"

namespace lmms
{

namespace gui { class Bass808View; }

class NotePlayHandle;

class Bass808 : public Instrument
{
	Q_OBJECT
public:
	Bass808(InstrumentTrack* _instrument_track);
	~Bass808() override = default;

	void playNote(NotePlayHandle* _n, SampleFrame* _working_buffer) override;
	void deleteNotePluginData(NotePlayHandle* _n) override {}

	void saveSettings(QDomDocument& doc, QDomElement& elem) override;
	void loadSettings(const QDomElement& elem) override;

	QString nodeName() const override { return "Bass808"; }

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

	friend class gui::Bass808View;
};

namespace gui
{
class Bass808View : public InstrumentViewFixedSize
{
	Q_OBJECT
public:
	Bass808View(Instrument* _instrument, QWidget* _parent);
};
}

} // namespace lmms

#endif // LMMS_BASS808_H

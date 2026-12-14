#ifndef LMMS_POLYFM_H
#define LMMS_POLYFM_H

#include "Instrument.h"
#include "InstrumentView.h"
#include "AutomatableModel.h"

namespace lmms
{

namespace gui { class MultiSamplerView; }

class NotePlayHandle;

class MultiSampler : public Instrument
{
	Q_OBJECT
public:
	MultiSampler(InstrumentTrack* _instrument_track);
	~MultiSampler() override = default;

	void playNote(NotePlayHandle* _n, SampleFrame* _working_buffer) override;
	void deleteNotePluginData(NotePlayHandle* _n) override {}

	void saveSettings(QDomDocument& doc, QDomElement& elem) override;
	void loadSettings(const QDomElement& elem) override;

	QString nodeName() const override { return "MultiSampler"; }

private:
	FloatModel m_volumeModel;
	FloatModel m_attackModel;
	FloatModel m_decayModel;
	FloatModel m_sustainModel;
	FloatModel m_releaseModel;

	gui::PluginView* instantiateView(QWidget* _parent) override;

	friend class gui::MultiSamplerView;
};

namespace gui
{
class MultiSamplerView : public InstrumentViewFixedSize
{
	Q_OBJECT
public:
	MultiSamplerView(Instrument* _instrument, QWidget* _parent);
};
}

} // namespace lmms

#endif // LMMS_POLYFM_H

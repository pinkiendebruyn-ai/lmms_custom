#ifndef LMMS_DRUMPADRACK_H
#define LMMS_DRUMPADRACK_H

#include "Instrument.h"
#include "InstrumentView.h"
#include "AutomatableModel.h"

namespace lmms
{

namespace gui { class DrumPadRackView; }

class NotePlayHandle;

class DrumPadRack : public Instrument
{
	Q_OBJECT
public:
	DrumPadRack(InstrumentTrack* _instrument_track);
	~DrumPadRack() override = default;

	void playNote(NotePlayHandle* _n, SampleFrame* _working_buffer) override;
	void deleteNotePluginData(NotePlayHandle* _n) override {}

	void saveSettings(QDomDocument& doc, QDomElement& elem) override;
	void loadSettings(const QDomElement& elem) override;

	QString nodeName() const override { return "DrumPadRack"; }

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

	friend class gui::DrumPadRackView;
};

namespace gui
{
class DrumPadRackView : public InstrumentViewFixedSize
{
	Q_OBJECT
public:
	DrumPadRackView(Instrument* _instrument, QWidget* _parent);
};
}

} // namespace lmms

#endif // LMMS_DRUMPADRACK_H

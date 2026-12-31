#ifndef LMMS_PLUCKSTRING_H
#define LMMS_PLUCKSTRING_H

#include "Instrument.h"
#include "InstrumentView.h"
#include "AutomatableModel.h"
#include <vector>

namespace lmms
{

namespace gui { class PluckStringView; }

class NotePlayHandle;

class PluckString : public Instrument
{
	Q_OBJECT
public:
	PluckString(InstrumentTrack* _instrument_track);
	~PluckString() override = default;

	void playNote(NotePlayHandle* _n, SampleFrame* _working_buffer) override;
	void deleteNotePluginData(NotePlayHandle* _n) override {}

	void saveSettings(QDomDocument& doc, QDomElement& elem) override;
	void loadSettings(const QDomElement& elem) override;

	QString nodeName() const override { return "PluckString"; }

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
	FloatModel m_pluck_amtModel;

	std::vector<float> pluck_buf;
	std::vector<float> lp_buf;
	int pluck_idx = 0;
	float prev_sample = 0.0f;

	gui::PluginView* instantiateView(QWidget* _parent) override;

	friend class gui::PluckStringView;
};

namespace gui
{
class PluckStringView : public InstrumentViewFixedSize
{
	Q_OBJECT
public:
	PluckStringView(Instrument* _instrument, QWidget* _parent);
};
}

} // namespace lmms

#endif // LMMS_PLUCKSTRING_H

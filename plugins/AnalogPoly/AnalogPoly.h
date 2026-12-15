#ifndef LMMS_ANALOGPOLY_H
#define LMMS_ANALOGPOLY_H

#include "Instrument.h"
#include "InstrumentView.h"
#include "AutomatableModel.h"

namespace lmms
{

namespace gui { class AnalogPolyView; }

class NotePlayHandle;

class AnalogPoly : public Instrument
{
	Q_OBJECT
public:
	AnalogPoly(InstrumentTrack* _instrument_track);
	~AnalogPoly() override = default;

	void playNote(NotePlayHandle* _n, SampleFrame* _working_buffer) override;
	void deleteNotePluginData(NotePlayHandle* _n) override {}

	void saveSettings(QDomDocument& doc, QDomElement& elem) override;
	void loadSettings(const QDomElement& elem) override;

	QString nodeName() const override { return "AnalogPoly"; }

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

	friend class gui::AnalogPolyView;
};

namespace gui
{
class AnalogPolyView : public InstrumentViewFixedSize
{
	Q_OBJECT
public:
	AnalogPolyView(Instrument* _instrument, QWidget* _parent);
};
}

} // namespace lmms

#endif // LMMS_ANALOGPOLY_H

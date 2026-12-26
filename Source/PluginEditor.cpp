#include "PluginEditor.h"

#include "NameFont.h"

using namespace engraved;
using namespace engraved::colour;

namespace
{
    constexpr float w = 900.0f, h = 650.0f, railY = 54.0f, cabTop = 252.0f, shelfTop = 596.0f, rule = 442.0f;

    // the instruments
    const P telegraph (426.0f, 142.0f), inGauge (118.0f, 88.0f), outGauge (734.0f, 88.0f);
    constexpr float telegraphR = 124.0f, gaugeR = 70.0f;
    float reductionAngle (float db) { return 1.36f - 2.72f * juce::jlimit (0.0f, 1.0f, -db / 30.0f); }     // 0 at the right, as on a meter
    float peakAngle (float db)      { return -2.2f + 4.4f * juce::jlimit (0.0f, 1.0f, (db + 60.0f) / 60.0f); }
}

void CommanderMeter::tick()
{
    const float g = proc.grDb.load();
    gr = g < gr ? g : gr + (g - gr) * 0.25f;
    auto fall = [] (float& shown, float peak) { const float db = juce::Decibels::gainToDecibels (peak, -60.0f); shown = db > shown ? db : juce::jmax (db, shown - 1.5f); };
    fall (inDb, proc.inPeak.exchange (0.0f));
    fall (outDb, proc.outPeak.exchange (0.0f));
    repaint();
}

// everything that stands still: the riveted bulkhead, the dials and their figures
void CommanderMeter::drawBridge (juce::Graphics& g)
{
    const float mw = (float) getWidth(), mh = (float) getHeight();
    const juce::Colour plate (0xff7d9289);
    g.fillAll (plate);
    juce::Random rnd (1939);
    g.setColour (ink.withAlpha (0.16f));
    for (int i = 0; i < 170; ++i)
    {
        const float x = rnd.nextFloat() * mw, y = rnd.nextFloat() * mh;
        cutLine (g, { x, y }, { x + 14.0f + 60.0f * rnd.nextFloat(), y }, 1.0f);
    }
    g.setColour (ink);
    for (float x : { 226.0f, mw - 226.0f }) g.fillRect (x - 0.9f, 0.0f, 1.8f, mh);
    auto rivet = [&g] (float x, float y)
    {
        g.setColour (ink);   g.fillEllipse (disc ({ x + 0.8f, y + 1.0f }, 3.4f));
        g.setColour (steel); g.fillEllipse (disc ({ x, y }, 2.5f));
    };
    for (float x = 12.0f; x < mw; x += 23.0f) { rivet (x, 10.0f); rivet (x, mh - 10.0f); }
    for (float x : { 216.0f, 236.0f, mw - 236.0f, mw - 216.0f }) for (float y = 32.0f; y < mh - 20.0f; y += 22.0f) rivet (x, y);

    // the telegraph: a brass-rimmed half round
    auto half = [] (P c, float radius, float foot)
    {
        juce::Path p;
        p.addCentredArc (c.x, c.y, radius, radius, 0, -juce::MathConstants<float>::halfPi, juce::MathConstants<float>::halfPi, true);
        p.lineTo (c.x + radius, c.y + foot); p.lineTo (c.x - radius, c.y + foot); p.closeSubPath();
        return p;
    };
    g.setColour (ink); g.fillPath (half (telegraph.translated (3.0f, 3.0f), telegraphR + 12.0f, 20.0f));
    inked (g, half (telegraph, telegraphR + 11.0f, 20.0f), brass, 2.8f, 0.10f, 4.0f);
    inked (g, half (telegraph, telegraphR, 10.0f), ivory, 2.2f, 0.0f);
    {
        juce::Path deep;        // the far end of the scale
        deep.addPieSegment (disc (telegraph, telegraphR - 6.0f), reductionAngle (-30.0f), reductionAngle (-20.0f), 0.56f);
        g.setColour (salmon); g.fillPath (deep);
    }
    g.setColour (ink);
    for (float k : { telegraphR - 6.0f, (telegraphR - 6.0f) * 0.56f })
    {
        juce::Path arc; arc.addCentredArc (telegraph.x, telegraph.y, k, k, 0, reductionAngle (-30.0f), reductionAngle (0.0f), true);
        g.strokePath (arc, juce::PathStrokeType (1.6f));
    }
    for (int db = 0; db <= 30; ++db)
    {
        const float a = reductionAngle ((float) -db);
        const bool major = db == 0 || db == 3 || db == 6 || db % 5 == 0;
        g.drawLine ({ turned (telegraph, a, telegraphR - 6.0f), turned (telegraph, a, telegraphR - (major ? 18.0f : 12.0f)) }, major ? 2.2f : 1.1f);
    }
    g.setFont (fonts->titleFont (18.0f));
    for (int db : { 0, 3, 6, 10, 15, 20, 30 })
        g.drawText (juce::String (db), R (30.0f, 18.0f).withCentre (turned (telegraph, reductionAngle ((float) -db), telegraphR - 31.0f)), juce::Justification::centred, false);
    g.setFont (fonts->titleFont (14.5f));
    g.drawText ("Gain Reduction", R (120.0f, 16.0f).withCentre (telegraph.translated (0.0f, -42.0f)), juce::Justification::centred, false);

    // the two gauges
    for (auto [centre, label] : { std::pair { inGauge, "In" }, std::pair { outGauge, "Out" } })
    {
        g.setColour (ink); g.fillEllipse (disc (centre.translated (3.0f, 3.0f), gaugeR + 10.0f));
        drawBall (g, centre, gaugeR + 9.0f, brass, 2.6f);
        g.setColour (ivory); g.fillEllipse (disc (centre, gaugeR));
        g.setColour (ink);   g.drawEllipse (disc (centre, gaugeR), 2.2f);
        juce::Path over; over.addCentredArc (centre.x, centre.y, gaugeR - 9.0f, gaugeR - 9.0f, 0, peakAngle (-6.0f), peakAngle (0.0f), true);
        g.setColour (hot); g.strokePath (over, juce::PathStrokeType (5.0f));
        g.setFont (fonts->labelFont (14.0f));
        for (int db = -60; db <= 0; db += 5)
        {
            const float a = peakAngle ((float) db);
            const bool major = db % 10 == 0;
            g.setColour (ink);
            g.drawLine ({ turned (centre, a, gaugeR - 5.0f), turned (centre, a, gaugeR - (major ? 14.0f : 10.0f)) }, major ? 2.0f : 1.1f);
            if (major) g.drawText (juce::String (-db), R (24.0f, 14.0f).withCentre (turned (centre, a, gaugeR - 23.0f)), juce::Justification::centred, false);
        }
        g.setFont (fonts->titleFont (17.0f));
        g.drawText (label, R (50.0f, 18.0f).withCentre (centre.translated (0.0f, 32.0f)), juce::Justification::centred, false);
    }
    g.setColour (ink);
    g.drawRect (0.0f, 0.0f, mw, mh, 2.8f);
}

void CommanderMeter::drawNeedle (juce::Graphics& g, juce::Point<float> pivot, float angle, float length, float tail, float thick)
{
    juce::Path n;
    n.startNewSubPath (0.0f, -length); n.lineTo (thick, 0.0f); n.lineTo (thick * 0.6f, tail); n.lineTo (-thick * 0.6f, tail); n.lineTo (-thick, 0.0f); n.closeSubPath();
    n.applyTransform (juce::AffineTransform::rotation (angle).translated (pivot));
    g.setColour (ink);
    g.fillPath (n);
}

void CommanderMeter::paint (juce::Graphics& g)
{
    bridge.paint (g, getWidth(), getHeight(), [this] (juce::Graphics& ig) { drawBridge (ig); });

    drawNeedle (g, telegraph, reductionAngle (gr), telegraphR - 15.0f, 0.0f, 5.0f);
    const auto plate = R (112.0f, 28.0f).withCentre (telegraph.translated (0.0f, 4.0f));
    g.setColour (ink);   g.fillRoundedRectangle (plate, 4.0f);
    g.setColour (brass); g.drawRoundedRectangle (plate.reduced (2.6f), 2.5f, 1.2f);
    g.setColour (ivory);
    g.setFont (fonts->titleFont (18.0f));
    g.drawText (juce::String (std::abs (gr) < 0.05f ? 0.0f : gr, 1) + " dB", plate, juce::Justification::centred, false);

    for (auto [centre, db] : { std::pair { inGauge, inDb }, std::pair { outGauge, outDb } })
    {
        drawNeedle (g, centre, peakAngle (db), gaugeR - 13.0f, 15.0f, 3.0f);
        g.setColour (brass); g.fillEllipse (disc (centre, 7.0f));
        g.setColour (ink);   g.drawEllipse (disc (centre, 7.0f), 2.0f);
        drawLamp (g, centre.translated (0.0f, 52.0f), 5.0f, db > -1.0f, hot);       // over
    }
}

TheCommanderEditor::TheCommanderEditor (TheCommanderProcessor& p)
    : AudioProcessorEditor (&p), processor (p), meter (p)
{
    nameFace = juce::Typeface::createSystemTypefaceFor (nameplate::font, sizeof nameplate::font);
    setLookAndFeel (&look);
    content.setLookAndFeel (&look);     // so the controls have it as they are made
    content.setInterceptsMouseClicks (false, true);
    content.addAndMakeVisible (meter);

    setupKnob (input,     "input",     "Input",      " dB");
    setupKnob (threshold, "threshold", "Threshold",  " dB");
    setupKnob (attack,    "attack",    "Attack",     " ms");
    setupKnob (release,   "release",   "Release",    " ms");
    setupKnob (colour,    "colour",    "Colour",     " %");
    setupKnob (mix,       "mix",       "Mix",        " %");
    setupKnob (output,    "output",    "Output",     " dB");
    setupKnob (expthr,    "expthr",    "Threshold",  " dB");
    setupKnob (expratio,  "expratio",  "Ratio 1:",   "");
    setupKnob (exprange,  "exprange",  "Range",      " dB");
    setupKnob (schpf,     "schpf",     "SC HPF",     " Hz");

    for (auto* t : { &compTitle, &expTitle })
    {
        t->setFont (look.fonts->titleFont (19.0f));
        content.addAndMakeVisible (*t);
    }
    compTitle.setText ("FET Compressor", juce::dontSendNotification);
    expTitle.setText ("Expander", juce::dontSendNotification);

    for (int i = 0; i < cmdr::kNumModes; ++i) modeBox.addItem (cmdr::modeName (i), i + 1);
    modeBox.setTooltip ("Compress: the FET compressor.  Expand: the downward expander.  Compand: both together.");
    content.addAndMakeVisible (modeBox);
    modeAtt = std::make_unique<CA> (processor.apvts, "mode", modeBox);

    for (int i = 0; i < cmdr::kNumRatios; ++i)
    {
        auto* b = ratioBtns.add (new juce::TextButton (cmdr::ratioName (i)));
        b->setColour (juce::TextButton::buttonOnColourId, light);
        b->setTooltip (i == cmdr::kNumRatios - 1 ? "All ratio buttons in: a hard, slamming ratio with extra drive and grit" : "Compression ratio");
        b->onClick = [this, i]
        {
            if (auto* prm = processor.apvts.getParameter ("ratio"))
            {
                prm->beginChangeGesture();
                prm->setValueNotifyingHost (prm->convertTo0to1 ((float) i));
                prm->endChangeGesture();
            }
            syncRatio();
        };
        content.addAndMakeVisible (b);
    }
    syncRatio();

    content.addAndMakeVisible (link);
    linkAtt = std::make_unique<BA> (processor.apvts, "link", link);

    {
        juce::StringArray factory;
        for (int i = 0; i < processor.getNumPresets(); ++i) factory.add (processor.getPresetName (i));
        presets = std::make_unique<ufx::PresetBar> (processor, "TheCommander", factory, [this] (int i) { processor.applyPreset (i); syncRatio(); });
        content.addAndMakeVisible (*presets);
    }

    addAndMakeVisible (content);
    setOpaque (true);
    setResizable (true, true);
    setResizeLimits (baseW * 2 / 3, baseH * 2 / 3, baseW * 2, baseH * 2);
    getConstrainer()->setFixedAspectRatio ((double) baseW / (double) baseH);
    setSize (baseW, baseH);
    startTimerHz (30);
}

TheCommanderEditor::~TheCommanderEditor()
{
    stopTimer();
    content.setLookAndFeel (nullptr);
    setLookAndFeel (nullptr);
}

void TheCommanderEditor::timerCallback() { meter.tick(); syncRatio(); }

void TheCommanderEditor::syncRatio()
{
    const int r = (int) processor.apvts.getRawParameterValue ("ratio")->load();
    for (int i = 0; i < ratioBtns.size(); ++i) ratioBtns[i]->setToggleState (i == r, juce::dontSendNotification);
}

void TheCommanderEditor::setupKnob (Knob& k, const juce::String& id, const juce::String& title, const juce::String& suffix)
{
    content.addAndMakeVisible (k.s);      // first, so its value box is made with our colours
    k.s.setSliderStyle (juce::Slider::RotaryVerticalDrag);
    k.s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 84, 20);
    k.s.setTextValueSuffix (suffix);
    k.l.setText (title, juce::dontSendNotification);
    k.l.setJustificationType (juce::Justification::centred);
    k.l.setFont (look.fonts->titleFont (17.0f));
    content.addAndMakeVisible (k.l);
    k.att = std::make_unique<SA> (processor.apvts, id, k.s);
}

// the ship's wheel, hung where the expander's row has room
void TheCommanderEditor::drawHelm (juce::Graphics& g, juce::Point<float> c, float radius)
{
    for (int i = 0; i < 8; ++i)
    {
        const float a = juce::MathConstants<float>::pi * ((float) i + 0.5f) / 4.0f;
        juce::Path spoke;
        spoke.addRoundedRectangle (-2.6f, -radius * 1.02f, 5.2f, radius, 2.0f);
        spoke.addEllipse (-4.4f, -radius * 1.40f, 8.8f, radius * 0.40f);        // the handle
        spoke.applyTransform (juce::AffineTransform::rotation (a).translated (c));
        inked (g, spoke, wood, 2.0f, 0.35f, 3.0f);
    }
    juce::Path rim;
    rim.setUsingNonZeroWinding (false);
    rim.addEllipse (disc (c, radius)); rim.addEllipse (disc (c, radius * 0.76f));
    inked (g, rim, wood, 2.6f, 0.22f, 3.6f);
    drawBall (g, c, radius * 0.27f, brass, 2.4f);
    g.setColour (ink); g.fillEllipse (disc (c, 3.0f));
}

void TheCommanderEditor::drawStill (juce::Graphics& g)
{
    const Room room { w, h, railY, shelfTop };
    drawWall (g, look.theme, room);
    drawShelf (g, *look.fonts, room, "FET Compressor and Expander");
    g.setColour (ink);
    g.setFont (juce::Font (juce::FontOptions (nameFace).withHeight (36.0f)));
    g.drawText ("The Commander", R (22, 5, 330, 44), juce::Justification::centredLeft, false);

    drawCabinet (g, look.theme.cabinet, { 24.0f, cabTop, w - 48.0f, shelfTop - cabTop });
    g.setColour (ink);
    g.fillRect (40.0f, rule, w - 80.0f, 1.2f);
    drawHelm (g, { 738.0f, 519.0f }, 45.0f);
}

void TheCommanderEditor::paint (juce::Graphics& g)
{
    g.addTransform (content.getTransform());
    scene.paint (g, baseW, baseH, [this] (juce::Graphics& ig) { drawStill (ig); });
}

void TheCommanderEditor::resized()
{
    content.setTransform (juce::AffineTransform::scale ((float) getWidth() / (float) baseW));
    content.setBounds (0, 0, baseW, baseH);

    presets->setBounds (baseW - 20 - 350, 12, 350, 28);
    modeBox.setBounds (baseW - 380 - 140, 12, 140, 28);
    meter.setBounds (24, 66, baseW - 48, 174);

    auto ratios = juce::Rectangle<int> (40, (int) cabTop + 14, baseW - 84, 30);
    compTitle.setBounds (ratios.removeFromLeft (158));
    link.setBounds (ratios.removeFromRight (122));
    ratios.removeFromRight (12);
    const int bw = juce::jmin (84, ratios.getWidth() / cmdr::kNumRatios - 6);
    for (auto* b : ratioBtns) { b->setBounds (ratios.removeFromLeft (bw)); ratios.removeFromLeft (6); }

    const int cw = (baseW - 80) / 7;
    auto place = [cw] (Knob& k, juce::Rectangle<int>& row)
    {
        auto c = row.removeFromLeft (cw);
        k.l.setBounds (c.removeFromTop (20));
        k.s.setBounds (c);
    };
    auto row1 = juce::Rectangle<int> (40, (int) cabTop + 52, baseW - 80, 134);
    for (Knob* k : { &input, &threshold, &attack, &release, &colour, &mix, &output }) place (*k, row1);
    expTitle.setBounds (40, (int) rule + 4, 150, 22);
    auto row2 = juce::Rectangle<int> (40, (int) rule + 22, baseW - 80, 126);
    for (Knob* k : { &expthr, &expratio, &exprange, &schpf }) place (*k, row2);
}

#include "PluginEditor.h"

namespace
{
    const juce::Colour bg       { 0xff090b0d };
    const juce::Colour panel    { 0xff14191d };
    const juce::Colour edge     { 0xff39434a };
    const juce::Colour text     { 0xffe6ecee };
    const juce::Colour muted    { 0xff829097 };
    const juce::Colour accent   { 0xffa8f0df };
    const juce::Colour accent2  { 0xffb7a6ff };
}

NullFillAudioProcessorEditor::NullLookAndFeel::NullLookAndFeel()
{
    setColour(juce::Slider::textBoxTextColourId, text);
    setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff101518));
    setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff343e43));
    setColour(juce::ComboBox::textColourId, text);
    setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff101518));
    setColour(juce::ComboBox::outlineColourId, edge);
    setColour(juce::ComboBox::arrowColourId, accent);
    setColour(juce::ToggleButton::textColourId, text);
}

void NullFillAudioProcessorEditor::NullLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h,
                                                                      float position, float startAngle, float endAngle,
                                                                      juce::Slider& slider)
{
    const float size = (float) juce::jmin(w, h) * 0.72f;
    const float cx = x + w * 0.5f;
    const float cy = y + h * 0.43f;
    const float r = size * 0.5f;
    const auto bounds = juce::Rectangle<float>(cx-r, cy-r, size, size);
    juce::DropShadow(juce::Colours::black.withAlpha(0.75f), 9, { 0, 4 }).drawForRectangle(g, bounds.toNearestInt());

    juce::ColourGradient body(juce::Colour(0xff465159), cx-r, cy-r, juce::Colour(0xff101518), cx+r, cy+r, false);
    body.addColour(0.42, juce::Colour(0xff242d33));
    g.setGradientFill(body);
    g.fillEllipse(bounds);
    g.setColour(juce::Colour(0xff65727a).withAlpha(0.75f));
    g.drawEllipse(bounds, 1.1f);
    g.setColour(juce::Colour(0xff0a0d0f));
    g.drawEllipse(bounds.reduced(4.0f), 2.0f);

    const float arcRadius = r - 7.0f;
    juce::Path track;
    track.addCentredArc(cx, cy, arcRadius, arcRadius, 0.0f, startAngle, endAngle, true);
    g.setColour(juce::Colour(0xff303b41));
    g.strokePath(track, juce::PathStrokeType(3.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    juce::Path value;
    const float angle = startAngle + position * (endAngle - startAngle);
    value.addCentredArc(cx, cy, arcRadius, arcRadius, 0.0f, startAngle, angle, true);
    g.setColour(accent.withAlpha(0.92f));
    g.strokePath(value, juce::PathStrokeType(3.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    const float pointerLength = r * 0.56f;
    juce::Path pointer;
    pointer.addRoundedRectangle(-1.4f, -pointerLength, 2.8f, pointerLength * 0.52f, 1.2f);
    g.setColour(juce::Colour(0xfff0ffff));
    g.fillPath(pointer, juce::AffineTransform::rotation(angle).translated(cx, cy));
    g.setColour(juce::Colours::white.withAlpha(0.10f));
    g.fillEllipse(bounds.reduced(size * 0.16f).translated(-1.0f, -1.0f));

    if (slider.isMouseOverOrDragging())
    {
        g.setColour(accent.withAlpha(0.10f));
        g.fillEllipse(bounds.expanded(3.0f));
    }
}

void NullFillAudioProcessorEditor::NullLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                                                          const juce::Colour&, bool highlighted, bool down)
{
    auto b = button.getLocalBounds().toFloat().reduced(1.0f);
    const bool on = button.getToggleState();
    juce::ColourGradient glass(down ? juce::Colour(0xff26343a) : juce::Colour(0xff303b42), b.getX(), b.getY(),
                               juce::Colour(0xff101518), b.getX(), b.getBottom(), false);
    g.setGradientFill(glass);
    g.fillRoundedRectangle(b, 5.0f);
    g.setColour(on ? accent.withAlpha(0.85f) : edge.withAlpha(highlighted ? 1.0f : 0.75f));
    g.drawRoundedRectangle(b, 5.0f, 1.0f);
    g.setColour(juce::Colours::white.withAlpha(0.09f));
    g.drawLine(b.getX()+5.0f, b.getY()+1.0f, b.getRight()-5.0f, b.getY()+1.0f, 1.0f);
}

void NullFillAudioProcessorEditor::NullLookAndFeel::drawComboBox(juce::Graphics& g, int w, int h, bool, int, int, int, int, juce::ComboBox& box)
{
    auto b = juce::Rectangle<float>(0.0f, 0.0f, (float)w, (float)h).reduced(1.0f);
    juce::ColourGradient glass(juce::Colour(0xff293238), 0.0f, 0.0f, juce::Colour(0xff101518), 0.0f, (float)h, false);
    g.setGradientFill(glass);
    g.fillRoundedRectangle(b, 5.0f);
    g.setColour(edge);
    g.drawRoundedRectangle(b, 5.0f, 1.0f);
    juce::Path arrow;
    const float ax = (float)w - 19.0f, ay = (float)h * 0.5f;
    arrow.startNewSubPath(ax-4.0f, ay-2.0f);
    arrow.lineTo(ax, ay+2.0f);
    arrow.lineTo(ax+4.0f, ay-2.0f);
    g.setColour(accent);
    g.strokePath(arrow, juce::PathStrokeType(1.5f));
    juce::ignoreUnused(box);
}

NullFillAudioProcessorEditor::Control::Control(const juce::String& name, NullLookAndFeel& look)
{
    label.setText(name, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setColour(juce::Label::textColourId, muted);
    label.setFont(juce::Font(10.0f, juce::Font::bold));
    addAndMakeVisible(label);
    slider.setLookAndFeel(&look);
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 17);
    slider.setPopupDisplayEnabled(true, true, nullptr);
    addAndMakeVisible(slider);
}

void NullFillAudioProcessorEditor::Control::resized()
{
    label.setBounds(0, 0, getWidth(), 17);
    slider.setBounds(0, 13, getWidth(), getHeight()-13);
}

NullFillAudioProcessorEditor::NullFillAudioProcessorEditor(NullFillAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p),
      modeAttachment(processor.parameters, "mode", modeBox),
      evolveAttachment(processor.parameters, "evolve", evolveButton)
{
    setLookAndFeel(&look);
    setSize(1040, 730);
    setResizable(true, true);
    setResizeLimits(900, 650, 1440, 1000);

    title.setText("NULL//FILL", juce::dontSendNotification);
    title.setFont(juce::Font(juce::FontOptions(34.0f, juce::Font::bold)));
    title.setColour(juce::Label::textColourId, text);
    addAndMakeVisible(title);
    subtitle.setText("VOCAL MATTER / SILENCE-ONLY SYNTHESIS ENGINE", juce::dontSendNotification);
    subtitle.setFont(juce::Font(10.0f, juce::Font::bold));
    subtitle.setColour(juce::Label::textColourId, muted);
    addAndMakeVisible(subtitle);
    creator.setText("CREATED BY LEONEL FEIJOÓ", juce::dontSendNotification);
    creator.setFont(juce::Font(10.0f, juce::Font::bold));
    creator.setColour(juce::Label::textColourId, accent2);
    creator.setJustificationType(juce::Justification::centredRight);
    addAndMakeVisible(creator);
    status.setJustificationType(juce::Justification::centredRight);
    status.setFont(juce::Font(10.0f, juce::Font::bold));
    status.setColour(juce::Label::textColourId, accent);
    addAndMakeVisible(status);

    const std::array<juce::String, 11> names { "THRESHOLD", "GAP HOLD", "GRAIN", "DENSITY", "MUTATION", "PITCH", "MATTER", "SPECTRAL", "SPACE", "WET", "OUTPUT" };
    const std::array<juce::String, 11> ids { "threshold", "gap", "grain", "density", "mutation", "pitch", "matter", "spectral", "space", "mix", "output" };
    for (size_t i = 0; i < controls.size(); ++i)
    {
        controls[i] = std::make_unique<Control>(names[i], look);
        addAndMakeVisible(*controls[i]);
        attachments[i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.parameters, ids[i], controls[i]->slider);
    }

    modeBox.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(modeBox);
    modeLabel.setText("MUTATION FIELD", juce::dontSendNotification);
    modeLabel.setFont(juce::Font(9.0f, juce::Font::bold));
    modeLabel.setColour(juce::Label::textColourId, muted);
    addAndMakeVisible(modeLabel);
    evolveButton.setLookAndFeel(&look);
    evolveButton.setColour(juce::ToggleButton::textColourId, text);
    addAndMakeVisible(evolveButton);
    mutateButton.setLookAndFeel(&look);
    mutateButton.onClick = [this] { randomize(); };
    addAndMakeVisible(mutateButton);
    startTimerHz(24);
}

void NullFillAudioProcessorEditor::randomize()
{
    auto set = [this](const char* id, float normalized)
    {
        if (auto* parameter = processor.parameters.getParameter(id))
            parameter->setValueNotifyingHost(juce::jlimit(0.0f, 1.0f, normalized));
    };
    juce::Random r;
    set("mode", r.nextFloat());
    set("mutation", 0.55f + r.nextFloat() * 0.45f);
    set("pitch", r.nextFloat());
    set("matter", r.nextFloat());
    set("spectral", r.nextFloat());
    set("space", r.nextFloat());
}

void NullFillAudioProcessorEditor::timerCallback()
{
    pulse = 0.84f * pulse + 0.16f * processor.getGeneratedLevel();
    phase += 0.045f + pulse * 0.12f;
    const auto gap = processor.getGapState();
    status.setText(gap > 0.02f ? "● GAP ACTIVE / SYNTHESIZING" : (processor.getActivity() > 0.015f ? "● VOICE DETECTED / CAPTURING" : "○ WAITING FOR SOURCE"), juce::dontSendNotification);
    status.setColour(juce::Label::textColourId, gap > 0.02f ? accent : muted);
    repaint();
}

void NullFillAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(bg);
    auto outer = getLocalBounds().toFloat().reduced(14.0f);
    juce::ColourGradient chassis(juce::Colour(0xff20272c), outer.getX(), outer.getY(), juce::Colour(0xff0b0e10), outer.getRight(), outer.getBottom(), false);
    chassis.addColour(0.42, juce::Colour(0xff111619));
    g.setGradientFill(chassis);
    g.fillRoundedRectangle(outer, 13.0f);
    g.setColour(juce::Colour(0xff53616a).withAlpha(0.65f));
    g.drawRoundedRectangle(outer, 13.0f, 1.2f);
    g.setColour(juce::Colours::white.withAlpha(0.045f));
    g.drawLine(outer.getX()+14.0f, outer.getY()+2.0f, outer.getRight()-14.0f, outer.getY()+2.0f, 1.0f);

    // Header glass plate
    auto header = juce::Rectangle<float>(30.0f, 25.0f, (float)getWidth()-60.0f, 92.0f);
    g.setColour(juce::Colour(0xff080b0d).withAlpha(0.72f));
    g.fillRoundedRectangle(header, 8.0f);
    g.setColour(edge.withAlpha(0.7f));
    g.drawRoundedRectangle(header, 8.0f, 1.0f);

    // Live silence field: a spectral instrument display, not a waveform copy.
    auto field = juce::Rectangle<float>(30.0f, 133.0f, (float)getWidth()-60.0f, 176.0f);
    juce::ColourGradient glass(juce::Colour(0xff10191d), field.getX(), field.getY(), juce::Colour(0xff080d10), field.getRight(), field.getBottom(), false);
    g.setGradientFill(glass);
    g.fillRoundedRectangle(field, 8.0f);
    g.setColour(juce::Colour(0xff35454c));
    g.drawRoundedRectangle(field, 8.0f, 1.0f);
    g.setColour(muted.withAlpha(0.55f));
    g.setFont(9.0f);
    g.drawText("SOURCE MEMORY  /  GAP FIELD  /  MUTATION OUTPUT", 48, 143, 360, 14, juce::Justification::left);
    g.drawText("LIVE SPECTRAL ORGANISM", getWidth()-250, 143, 200, 14, juce::Justification::right);

    const float left = 52.0f, right = (float)getWidth()-52.0f;
    const float cy = 226.0f;
    g.setColour(juce::Colour(0xff233239));
    g.drawLine(left, cy, right, cy, 1.0f);
    const int bars = juce::jmax(64, (getWidth()-110)/7);
    for (int i = 0; i < bars; ++i)
    {
        const float t = (float)i / (float)juce::jmax(1, bars-1);
        const float envelope = std::sin(t * 21.0f + phase) * std::cos(t * 8.7f - phase * 0.47f);
        const float fine = std::sin(t * 89.0f + phase * 1.8f);
        const float h = 3.0f + std::abs(envelope * 0.65f + fine * 0.35f) * (7.0f + pulse * 125.0f);
        const float x = juce::jmap(t, left, right);
        const auto c = (i % 9 == 0) ? accent : (i % 3 == 0 ? accent2.withAlpha(0.72f) : juce::Colour(0xff78959a).withAlpha(0.48f));
        g.setColour(c.withAlpha(0.28f + juce::jlimit(0.0f, 0.65f, pulse)));
        g.drawLine(x, cy-h, x, cy+h, (i % 9 == 0) ? 2.0f : 1.0f);
    }
    g.setColour(muted);
    g.setFont(9.0f);
    g.drawText("01  LISTEN", 49, 283, 100, 13, juce::Justification::left);
    g.drawText("02  MUTATE", getWidth()/2-50, 283, 100, 13, juce::Justification::centred);
    g.drawText("03  RELEASE INTO SILENCE", getWidth()-245, 283, 195, 13, juce::Justification::right);

    auto controlPlate = juce::Rectangle<float>(30.0f, 382.0f, (float)getWidth()-60.0f, (float)getHeight()-398.0f);
    g.setColour(juce::Colour(0xff0a0e10).withAlpha(0.68f));
    g.fillRoundedRectangle(controlPlate, 8.0f);
    g.setColour(edge.withAlpha(0.55f));
    g.drawRoundedRectangle(controlPlate, 8.0f, 1.0f);
    g.setColour(muted);
    g.setFont(9.0f);
    g.drawText("ENGINE PARAMETERS  /  PHYSICAL CONTROL SURFACE", 48, 391, 400, 14, juce::Justification::left);

    // Small machined fasteners
    for (auto pt : { juce::Point<float>(22,22), juce::Point<float>((float)getWidth()-22,22), juce::Point<float>(22,(float)getHeight()-22), juce::Point<float>((float)getWidth()-22,(float)getHeight()-22) })
    {
        g.setColour(juce::Colour(0xff59636a)); g.fillEllipse(pt.x-3.0f, pt.y-3.0f, 6.0f, 6.0f);
        g.setColour(juce::Colour(0xff111518)); g.drawLine(pt.x-1.8f, pt.y+1.8f, pt.x+1.8f, pt.y-1.8f, 0.8f);
    }
}

void NullFillAudioProcessorEditor::resized()
{
    const int w = getWidth();
    title.setBounds(48, 35, 310, 43);
    subtitle.setBounds(51, 78, 420, 16);
    creator.setBounds(w-390, 37, 330, 17);
    status.setBounds(w-390, 67, 330, 18);
    modeLabel.setBounds(49, 326, 160, 15);
    modeBox.setBounds(49, 344, 250, 30);
    evolveButton.setBounds(316, 344, 170, 30);
    mutateButton.setBounds(499, 344, 135, 30);

    const int columns = 6;
    const int margin = 44;
    const int gap = 8;
    const int cellW = (w - margin*2 - gap*(columns-1)) / columns;
    const int cellH = 145;
    const int startY = 415;
    for (size_t i = 0; i < controls.size(); ++i)
    {
        const int row = (int)i / columns;
        const int col = (int)i % columns;
        controls[i]->setBounds(margin + col*(cellW+gap), startY + row*cellH, cellW, cellH);
    }
}

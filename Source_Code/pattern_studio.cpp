// Pattern Studio: 31 patterns, C++ and Python source (SFML 3)
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <fstream>
#include <optional>
#include <sstream>
#include <vector>
#include "patterns.h"
#include "sources.h"
#include "extra.h"

struct Setting { string label; vector<string> choices; int index; };
struct Pattern { string name; int group; vector<Setting> settings; };

sf::Color BG, PANEL, LINE, TEXT, MUTED, C1, C2, C3;
void theme(bool dark) {
    if (dark) {  // charcoal with warm accents
        BG={24,24,27}; PANEL={35,35,40}; LINE={63,63,70}; TEXT={244,244,245}; MUTED={161,161,170};
        C1={251,191,36}; C2={251,146,120}; C3={134,214,170};
    } else {     // warm paper
        BG={250,247,242}; PANEL={255,255,255}; LINE={226,220,210}; TEXT={41,37,36}; MUTED={120,113,108};
        C1={180,83,9}; C2={190,58,52}; C3={21,110,90};
    }
}
sf::RenderWindow window;
sf::Font ui, mono;
sf::Vector2f mouse;
bool clicked = false;
float slide = 0;  // page transition offset

vector<string> range(int from, int to, int step = 1) {
    vector<string> v;
    for (int i = from; i <= to; i += step) v.push_back(to_string(i));
    return v;
}

void box(float x, float y, float w, float h, sf::Color color, float radius = 10) {
    if (y > 70) y += slide;
    sf::ConvexShape shape(32);
    const float cx[4] = {x + w - radius, x + radius, x + radius, x + w - radius};
    const float cy[4] = {y + h - radius, y + h - radius, y + radius, y + radius};
    for (int i = 0; i < 32; i++) {
        float angle = ((i / 8) * 90 + (i % 8) * 90.f / 7) * 3.14159f / 180;
        shape.setPoint(i, {cx[i / 8] + radius * cos(angle), cy[i / 8] + radius * sin(angle)});
    }
    shape.setFillColor(color);
    window.draw(shape);
}

void card(float x, float y, float w, float h) {
    box(x, y, w, h, LINE, 14);
    box(x + 1, y + 1, w - 2, h - 2, PANEL, 13);
}

// Draws letters at the screen's real pixel size so they stay sharp
void text(const sf::Font& font, const string& s, float x, float y, float size, sf::Color color = TEXT) {
    float scale = window.getSize().y / window.getView().getSize().y;
    sf::Text t(font, s, unsigned(max(6.f, size * scale)));
    t.setScale({1 / scale, 1 / scale});
    t.setPosition({x, y > 70 ? y + slide : y});
    t.setFillColor(color);
    window.draw(t);
}

bool button(const string& label, float x, float y, float w, float h, sf::Color accent, bool on = false) {
    bool hover = sf::FloatRect({x, y}, {w, h}).contains(mouse);
    if (hover) y -= 2;  // lift on hover
    box(x, y, w, h, on || hover ? accent : LINE, 9);
    if (!on) box(x + 1, y + 1, w - 2, h - 2, PANEL, 8);
    text(ui, label, x + 12, y + h / 2 - 11, 15, on ? BG : hover ? accent : TEXT);
    return clicked && hover;
}

// Source code with line numbers and syntax colors, long lines wrapped
void drawCode(const string& source, int& scroll, float x, float y, bool py) {
    struct Row { int number; string code; };
    vector<Row> rows;
    istringstream in(source);
    int number = 1;
    for (string line; getline(in, line); number++) {
        rows.push_back({number, line.substr(0, 56)});
        for (size_t i = 56; i < line.size(); i += 52) rows.push_back({0, "    " + line.substr(i, 52)});
    }
    const int visible = 25;
    scroll = max(0, min(scroll, int(rows.size()) - visible));
    const string keywords = " def in and or not elif True False None int char void for while if else return const bool long new delete include using namespace break true false nullptr ";
    float scale = window.getSize().y / window.getView().getSize().y;
    float step = mono.getGlyph(U'M', unsigned(13 * scale), false).advance / scale;

    for (int r = 0; r < visible && scroll + r < int(rows.size()); r++) {
        const Row& row = rows[scroll + r];
        float py = y + r * 17.f;
        if (row.number) text(mono, to_string(row.number), x, py, 12, MUTED);
        const string& c = row.code;
        for (size_t i = 0; i < c.size();) {
            size_t end = i + 1;
            sf::Color color = TEXT;
            if ((py ? c[i] == '#' : c.compare(i, 2, "//") == 0)) { end = c.size(); color = MUTED; }
            else if (c[i] == '"' || c[i] == '\'') {
                while (end < c.size() && c[end] != c[i]) end += c[end] == '\\' ? 2 : 1;
                end = min(end + 1, c.size());
                color = C3;
            } else if (isalnum(static_cast<unsigned char>(c[i])) || c[i] == '_') {
                while (end < c.size() && (isalnum(static_cast<unsigned char>(c[end])) || c[end] == '_')) end++;
                if (isdigit(static_cast<unsigned char>(c[i]))) color = C3;
                else if (keywords.find(" " + c.substr(i, end - i) + " ") != string::npos) color = C2;
                else if (end < c.size() && (c[end] == '(' || c[end] == ' ')) color = C1;
            }
            if (c[i] != ' ') text(mono, c.substr(i, end - i), x + 34 + i * step, py, 13, color);
            i = end;
        }
    }
}

// Runs one of the original programs, typing the input and capturing what it prints
vector<string> generate(int which, const string& input) {
    istringstream in(input);
    ostringstream out;
    auto oldIn = cin.rdbuf(in.rdbuf());
    auto oldOut = cout.rdbuf(out.rdbuf());
    cin.clear();
    if (which < 22) PROGRAMS[which](); else EXTRA[which - 22]();
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);

    vector<string> lines;
    istringstream result(out.str());
    for (string line; getline(result, line);) {
        for (size_t tab; (tab = line.find('\t')) != string::npos;) line.replace(tab, 1, "    ");
        while (line.size() > 90) {  // wrap the long spiral output
            size_t cut = line.rfind("--> ", 86);
            if (cut == string::npos) break;
            lines.push_back(line.substr(0, cut + 3));
            line = line.substr(cut + 4);
        }
        lines.push_back(line);
    }
    while (!lines.empty() && lines.front().find_first_not_of(' ') == string::npos) lines.erase(lines.begin());
    while (!lines.empty() && lines.back().find_first_not_of(' ') == string::npos) lines.pop_back();
    return lines;
}

// Animated multi-colour output: sweeps in, then the colours flow
void drawArt(const vector<string>& lines, float left, float top, float size, int palette, float age, float now, bool dark) {
    const sf::Color sets[4][3] = {
        {{255,99,132}, {255,205,86}, {75,192,235}},    // candy
        {{34,211,238}, {59,130,246}, {45,212,191}},    // ocean
        {{251,113,133}, {251,146,60}, {250,204,21}},   // sunset
        {{74,222,128}, {163,230,53}, {45,212,191}}};   // forest
    float scale = window.getSize().y / window.getView().getSize().y;
    float step = mono.getGlyph(U'M', unsigned(max(6.f, size * scale)), false).advance / scale;
    for (size_t r = 0; r < lines.size(); r++)
        for (size_t c = 0; c < lines[r].size(); c += 2) {
            if (age * 60 < r * 2 + c * 0.5f) continue;
            float k = fmod(r * 0.11f + c * 0.04f + now * 0.5f, 3.f);
            int i = int(k);
            float f = k - i, dim = dark ? 1.f : 0.68f;
            sf::Color a = sets[palette][i], b = sets[palette][(i + 1) % 3];
            auto mix = [&](int p, int q) { return uint8_t((p + (q - p) * f) * dim); };
            text(mono, lines[r].substr(c, 2), left + c * step, top + r * size * 1.17f, size,
                 sf::Color(mix(a.r, b.r), mix(a.g, b.g), mix(a.b, b.b)));
        }
}

int main() {
    if (!ui.openFromFile("C:/Windows/Fonts/segoeuib.ttf") || !mono.openFromFile("C:/Windows/Fonts/consola.ttf")) {
        cout << "Windows fonts not found." << endl;
        return 1;
    }
    const vector<string> marks = {"*", "#", "@", "$", "+", "O", "X"};
    const vector<string> groups = {"Stars & shapes", "Numbers", "Letters & boards", "Fractals & art"};
    auto S = [](string l, vector<string> c, int i) { return Setting{l, c, i}; };
    vector<Pattern> patterns = {
        {"Asterisk triangles", 0, {S("Rows", range(1,10), 4)}},
        {"Diamond", 0, {S("Rows", range(2,20), 3)}},
        {"Hollow diamond", 0, {S("Size", range(3,25,2), 2)}},
        {"Filled cross", 0, {S("Size", range(2,15), 6)}},
        {"Hollow cross", 0, {S("Size", range(3,25,2), 2), S("Symbol", marks, 0)}},
        {"Half inverted star", 0, {S("Rows", range(2,24), 5)}},
        {"Inverted triangle", 0, {}},
        {"Adjustable diamond", 0, {S("Top rows", range(1,12), 3), S("Bottom rows", range(1,12), 2)}},
        {"Alphabet triangle", 2, {S("Rows", range(1,26), 4)}},
        {"Chess board", 2, {S("Squares", range(6,12,2), 1), S("Symbol", marks, 1), S("Start", {"w","b"}, 0)}},
        {"Hexagon art", 3, {}},
        {"Fibonacci diamond", 1, {S("Number", {"2","3","5","8","13"}, 2)}},
        {"Spiral matrix", 1, {S("Rows", range(1,6), 2), S("Columns", range(1,6), 3)}},
        {"Look and say", 1, {S("Start digit", range(1,9), 0), S("Terms", range(1,9), 5)}},
        {"Pascal triangle", 1, {S("Rows", range(1,14), 6)}},
        {"Floyd triangle", 1, {S("Rows", range(1,14), 5)}},
        {"Butterfly", 0, {S("Size", range(2,14), 4)}},
        {"Heart", 0, {S("Size", range(4,20,2), 3)}},
        {"Sierpinski", 3, {S("Rows", {"4","8","16","32"}, 2)}},
        {"Zigzag wave", 0, {S("Height", range(2,10), 3), S("Waves", range(1,8), 3)}},
        {"Number spiral", 1, {S("Size", range(2,12), 3)}},
        {"Number rings", 1, {S("Size", range(2,9), 2)}},
        {"Sierpinski carpet", 3, {S("Level", range(1,3), 2)}},
        {"Rule 30 automaton", 3, {S("Rows", range(8,40,4), 4)}},
        {"Ulam prime spiral", 3, {S("Size", range(7,41,2), 9)}},
        {"Mandelbrot set", 3, {S("Height", range(11,35,4), 3)}},
        {"DNA helix", 3, {S("Length", range(8,40,4), 4)}},
        {"Slash maze", 3, {S("Size", range(6,24,2), 4), S("Seed", range(1,20), 0)}},
        {"Ripple circles", 3, {S("Radius", range(3,18), 7)}},
        {"Pinwheel", 3, {S("Size", range(3,16), 5)}},
        {"Fish", 3, {S("Size", range(3,12), 3)}}};
    const int total = int(patterns.size());

    bool full = true, dark = true, refresh = true, wide = false, python = false;
    auto open = [&]() {
        if (full) window.create(sf::VideoMode::getDesktopMode(), "Pattern Studio", sf::State::Fullscreen);
        else window.create(sf::VideoMode({1280u, 720u}), "Pattern Studio");
        window.setFramerateLimit(60);
    };
    auto fitView = [&]() {
        float w = float(window.getSize().x), h = float(window.getSize().y);
        float viewW = max(1280.f, 720.f * w / h);
        window.setView(sf::View({640.f, 360.f}, {viewW, viewW * h / w}));
    };
    open(); fitView(); theme(dark);
    srand(unsigned(time(nullptr)));

    int page = 0, group = 0, current = 0, scroll = 0;  // pages: Home, Gallery, Studio, About
    string values, status;
    vector<string> lines;
    sf::Clock reveal, clock, moved;
    int palette = 0, lastKey = -1;
    const vector<string> paletteNames = {"Candy", "Ocean", "Sunset", "Forest"};
    auto show = [&](int i) { current = i; page = 2; refresh = true; scroll = 0; clicked = false; };

    while (window.isOpen()) {
        clicked = false;
        while (const optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
            if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) scroll -= int(wheel->delta * 3);
            if (event->is<sf::Event::Resized>()) fitView();
            if (const auto* m = event->getIf<sf::Event::MouseMoved>()) mouse = window.mapPixelToCoords(m->position);
            if (const auto* m = event->getIf<sf::Event::MouseButtonPressed>())
                if (m->button == sf::Mouse::Button::Left) {
                    mouse = window.mapPixelToCoords(m->position);
                    clicked = true;
                }
            if (const auto* key = event->getIf<sf::Event::TextEntered>())
                if (page == 2 && current == 12) {
                    char c = static_cast<char>(key->unicode);
                    if (key->unicode == 8 && !values.empty()) values.pop_back();
                    else if (values.size() < 150 && (isdigit(static_cast<unsigned char>(c)) || c == ' ' || c == '-'))
                        values += c;
                    refresh = true;
                }
        }
        window.clear(BG);
        float now = clock.getElapsedTime().asSeconds();
        int key = page * 1000 + group * 100 + current;
        if (key != lastKey) { lastKey = key; moved.restart(); }
        float t = min(1.f, moved.getElapsedTime().asSeconds() / 0.35f);
        slide = (1 - t) * (1 - t) * 40;
        text(ui, "Pattern Studio", 20, 18, 27, C1);
        const char* tabs[] = {"Home", "Gallery", "Studio", "About"};
        for (int i = 0; i < 4; i++)
            if (button(tabs[i], 290 + i * 110.f, 18, 100, 38, C1, page == i)) { page = i; clicked = false; }
        if (button(dark ? "Light mode" : "Dark mode", 874, 18, 130, 38, C3)) { dark = !dark; theme(dark); }
        if (button(full ? "Window" : "Full screen", 1016, 18, 130, 38, C3)) {
            full = !full; open(); fitView(); clicked = false;
        }
        if (button("Exit", 1158, 18, 102, 38, C2)) window.close();

        if (page == 0) {
            text(ui, "Code that draws.", 80, 130, 56);
            text(ui, to_string(total) + " patterns with live output, in C++ and Python", 82, 215, 20, MUTED);
            if (button("Browse gallery", 82, 270, 170, 46, C1, true)) { page = 1; clicked = false; }
            if (button("Surprise me", 268, 270, 150, 46, C2)) show(rand() % total);
            text(mono, "><(((o>", fmod(now * 90, 1400.f) - 120, 335 + 10 * sin(now * 3), 26, C3);
            text(mono, "<o)))><", 1300 - fmod(now * 60, 1420.f), 630 + 8 * sin(now * 2), 22, C2);
            for (int g = 0; g < 4; g++) {
                float x = 80 + g * 285.f;
                card(x, 390, 265, 200);
                int n = 0;
                for (auto& p : patterns) n += p.group == g;
                text(ui, to_string(n), x + 22, 410, 48, g % 2 ? C2 : C3);
                text(ui, groups[g], x + 22, 485, 20);
                if (button("Open", x + 22, 530, 100, 38, C1)) { group = g; page = 1; clicked = false; }
            }
        } else if (page == 1) {
            for (int g = 0; g < 4; g++)
                if (button(groups[g], 40 + g * 200.f, 84, 185, 40, C2, group == g)) group = g;
            int k = 0;
            for (int i = 0; i < total; i++) {
                if (patterns[i].group != group) continue;
                float x = 40 + (k % 4) * 302.f, y = 150 + (k / 4) * 130.f;
                k++;
                card(x, y, 290, 115);
                text(ui, patterns[i].name, x + 18, y + 18, 19);
                if (button("Open", x + 18, y + 62, 90, 36, C1)) show(i);
            }
        } else if (page == 2) {
            if (button("<", 20, 92, 40, 44, C1)) show((current + total - 1) % total);
            if (button(">", 66, 92, 40, 44, C1)) show((current + 1) % total);
            Pattern& p = patterns[current];
            text(ui, p.name, 122, 100, 24, C1);
            float x = 450;
            for (Setting& s : p.settings) {
                int n = int(s.choices.size());
                text(ui, s.label, x, 76, 13, MUTED);
                if (button("-", x, 98, 40, 38, C2)) { s.index = (s.index + n - 1) % n; refresh = true; }
                text(ui, s.choices[s.index], x + 58, 104, 20);
                if (button("+", x + 100, 98, 40, 38, C2)) { s.index = (s.index + 1) % n; refresh = true; }
                x += 175;
            }
            if (current == 12)
                text(ui, values.empty() ? "Type to enter values" : values.substr(values.size() > 24 ? values.size() - 24 : 0),
                     840, 106, 14, C3);
            if (refresh) {
                string input;
                for (const Setting& s : p.settings) input += s.choices[s.index] + " ";
                if (current == 7)
                    input = to_string(stoi(p.settings[0].choices[p.settings[0].index]) +
                                      stoi(p.settings[1].choices[p.settings[1].index])) + " " + input;
                if (current == 12) {
                    istringstream typed(values);
                    int count = (p.settings[0].index + 1) * (p.settings[1].index + 1), number;
                    for (int i = 1; i <= count; i++) input += to_string(typed >> number ? number : i) + " ";
                }
                lines = generate(current, input);
                reveal.restart(); refresh = false; status = "";
            }

            float outW = wide ? 1240.f : 610.f;
            card(20, 152, outW, 552);
            text(ui, "Output", 40, 164, 16, C3);
            size_t widest = 1;
            for (const string& line : lines) widest = max(widest, line.size());
            float size = min({24.f, (outW - 40) / (widest * 0.56f), 440.f / (max<size_t>(lines.size(), 1) * 1.17f)});
            float left = 20 + (outW - widest * size * 0.55f) / 2;
            float top = 198 + (440 - lines.size() * size * 1.17f) / 2;
            drawArt(lines, left, top, size, palette, reveal.getElapsedTime().asSeconds(), now, dark);
            if (button(paletteNames[palette], outW - 190, 162, 90, 34, C1)) { palette = (palette + 1) % 4; reveal.restart(); }
            if (button("Replay", outW - 90, 162, 90, 34, C1)) reveal.restart();
            string all;
            for (const string& line : lines) all += line + "\n";
            if (button("Copy output", 36, 654, 130, 38, C1)) { sf::Clipboard::setString(all); status = "Output copied"; }
            if (button("Save", 176, 654, 80, 38, C1)) { ofstream("pattern.txt") << all; status = "Saved pattern.txt"; }
            if (button(wide ? "Show code" : "Expand", 266, 654, 115, 38, C1)) wide = !wide;
            text(ui, status, 395, 664, 13, C3);

            if (!wide) {
                const char* source = current < 22 ? (python ? PY[current] : CPP[current])
                                                  : (python ? EXTRA_PY[current - 22] : EXTRA_CPP[current - 22]);
                card(644, 152, 616, 552);
                if (button("C++", 660, 162, 80, 36, C2, !python)) { python = false; scroll = 0; }
                if (button("Python", 748, 162, 100, 36, C2, python)) { python = true; scroll = 0; }
                drawCode(source, scroll, 660, 212, python);
                if (button("Copy code", 660, 654, 120, 38, C2)) { sf::Clipboard::setString(source); status = "Code copied"; }
                text(ui, "Scroll with the mouse wheel", 1050, 664, 13, MUTED);
            }
        } else {
            card(240, 150, 800, 420);
            text(ui, "About", 280, 180, 34, C1);
            const char* about[] = {"Pattern programs by Irha Azhar Kazmi.", "Built with C++17 and SFML 3.",
                "Gallery: pick a category, then open a pattern.", "Studio: change settings, copy or save the output.",
                "Switch between C++ and Python source.", "The live output is produced by the C++ version."};
            for (int i = 0; i < 6; i++) text(ui, about[i], 280, 260 + i * 44.f, 19);
        }
        if (t < 1) {  // fade the new page in
            sf::RectangleShape veil({3000.f, 2000.f});
            veil.setPosition({-800.f, 72.f});
            veil.setFillColor(sf::Color(BG.r, BG.g, BG.b, uint8_t((1 - t) * 255)));
            window.draw(veil);
        }
        window.display();
    }
}

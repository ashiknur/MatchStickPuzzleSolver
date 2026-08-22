#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <string>
#include <algorithm>
#include <optional>

using namespace std;
using namespace sf;
// Define segment positions for seven-segment display (relative to a digit's position)
const Vector2f segmentSize(100.f, 20.f); // Width, Height of a segment

// Map to store which segments are active for each digit (0 to 9)
map<int, vector<bool>> digitSegments = {
    {0, {true, true, true, true, true, true, false}},     // 0
    {1, {false, true, true, false, false, false, false}}, // 1
    {2, {true, true, false, true, true, false, true}},    // 2
    {3, {true, true, true, true, false, false, true}},    // 3
    {4, {false, true, true, false, false, true, true}},   // 4
    {5, {true, false, true, true, false, true, true}},    // 5
    {6, {true, false, true, true, true, true, true}},     // 6
    {7, {true, true, true, false, false, false, false}},  // 7
    {8, {true, true, true, true, true, true, true}},      // 8
    {9, {true, true, true, true, false, true, true}}      // 9
};

// Function to create a sprite segment (matchstick)
Sprite createSegmentSprite(const Texture& texture, Vector2f position, float rotation = 0.f)
{
    Sprite sprite(texture); // SFML 3: Sprite has no default ctor, must be given a texture
    sprite.setScale({ 0.5f, 0.5f });
    sprite.setPosition(position);
    sprite.setRotation(sf::degrees(rotation)); // SFML 3: rotation is sf::Angle, not float
    return sprite;
}

// Function to draw a digit using matchstick sprites
void drawDigit(RenderWindow& window, int digit, Vector2f position, const Texture& texture)
{
    // Get the active segments for the digit
    vector<bool> segments = digitSegments[digit];

    // Define the relative positions of each segment (a-g)
    vector<Vector2f> segmentPositions = {
        {position.x + 25, position.y + 10},                    // a--
        {position.x + segmentSize.x + 23, position.y + 10.f},  // b
        {position.x + segmentSize.x + 23, position.y + 120.f}, // c
        {position.x + 25, position.y + 230.f},                 // d--
        {position.x + 20, position.y + 120.f},                 // e
        {position.x + 20, position.y + 10.f},                  // f
        {position.x + 25, position.y + 120.f},                 // g--
    };

    // Define rotations for segments (0 means horizontal, 90 means vertical)
    vector<float> segmentRotations = { -90.f, 0.f, 0.f, -90.f, 0.f, 0.f, -90.f };

    // Draw the active segments using sprites
    for (int i = 0; i < 7; ++i)
    {
        if (segments[i])
        {
            Sprite segment = createSegmentSprite(texture, segmentPositions[i], segmentRotations[i]);
            window.draw(segment);
        }
    }
}

// Function to draw the '+' symbol using matchsticks
void drawPlus(RenderWindow& window, Vector2f position, const Texture& texture)
{
    // Vertical and horizontal segments for '+'
    Sprite horizontal = createSegmentSprite(texture, { position.x + 25, position.y + 120 }, -90.f);
    Sprite vertical = createSegmentSprite(texture, { position.x + 70, position.y + 60 }, 0.f);

    window.draw(vertical);
    window.draw(horizontal);
}

// Function to draw the '-' symbol using matchsticks
void drawMinus(RenderWindow& window, Vector2f position, const Texture& texture)
{
    // Horizontal segment for '-'
    Sprite horizontal = createSegmentSprite(texture, { position.x + 25, position.y + 110 }, -90.f);
    window.draw(horizontal);
}

// Function to draw the '=' symbol using matchsticks
void drawEquals(RenderWindow& window, Vector2f position, const Texture& texture)
{
    // Two horizontal segments for '='
    Sprite upper = createSegmentSprite(texture, { position.x + 25, position.y + 90 }, -90.f);
    Sprite lower = createSegmentSprite(texture, { position.x + 25, position.y + 140 }, -90.f);

    window.draw(upper);
    window.draw(lower);
}

// Function to draw any character (digit or operator)
int drawCharacter(RenderWindow& window, char character, Vector2f position, const Texture& texture)
{
    if (isdigit(character))
    {
        int digit = character - '0';
        drawDigit(window, digit, position, texture);
        return 1;
    }
    else if (character == '+')
    {
        drawPlus(window, position, texture);
        return 1;
    }
    else if (character == '-')
    {
        drawMinus(window, position, texture);
        return 1;
    }
    else if (character == '=')
    {
        drawEquals(window, position, texture);
        return 1;
    }
    else
        return 0;
}

vector<char> legals = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '-', '=' };

map<char, set<char>> adds;
map<char, set<char>> subs;
map<char, set<char>> trans;

void add(char c1, char c2)
{
    adds[c1].insert(c2);
    subs[c2].insert(c1);
}

void transform(char c1, char c2)
{
    trans[c1].insert(c2);
    trans[c2].insert(c1);
}

void makeRules()
{
    for (char c : legals)
    {
        adds[c] = set<char>();
        subs[c] = set<char>();
        trans[c] = set<char>();
    }

    // Add matchstick transformations
    add('-', '+');
    add('0', '8');
    add('1', '7');
    add('3', '9');
    add('5', '9');
    add('5', '6');
    add('6', '8');
    add('9', '8');

    transform('0', '9');
    transform('0', '6');
    transform('3', '5');
    transform('3', '2');
    transform('6', '9');
}

int evaluate(string input)
{
    int pos = static_cast<int>(input.find('=')); // fixed size_t -> int warning
    // cout << pos << endl;
    string left = input.substr(0, pos);
    string right = input.substr(pos + 1);
    string s = left;
    int n = 0;
    int ans = 0;
    string temp = "";
    bool sign = true; // false = minus, true = plus
    for (size_t i = 0; i < s.size(); i++)
    {
        if (s[i] != '+' && s[i] != '-')
            temp += s[i];
        else
        {
            if (sign)
                ans += stoi(temp), temp = "";
            else
                ans -= stoi(temp), temp = "";

            if (s[i] == '-')
                sign = false;
            else
                sign = true;
        }
    }
    if (sign)
        ans += stoi(temp), temp = "";
    else
        ans -= stoi(temp), temp = "";

    s = right;
    int ans1 = 0;
    temp = "";

    sign = true; // false = minus, true = plus
    for (size_t i = 0; i < s.size(); i++)
    {
        if (s[i] != '+' && s[i] != '-')
            temp += s[i];
        else
        {
            if (sign)
                ans1 += stoi(temp), temp = "";
            else
                ans1 -= stoi(temp), temp = "";

            if (s[i] == '-')
                sign = false;
            else
                sign = true;
        }
    }
    if (sign)
        ans1 += stoi(temp), temp = "";
    else
        ans1 -= stoi(temp), temp = "";
    return ans == ans1;
}

string mutate(string s, int pos, char ch)
{
    s[pos] = ch;
    return s;
}

vector<string> solve(string input)
{
    vector<string> solutions;
    if (evaluate(input))
        solutions.push_back(input);
    for (size_t i = 0; i < input.size(); i++)
    {
        for (auto ch : trans[input[i]])
        {
            if (evaluate(mutate(input, static_cast<int>(i), ch)))
            {
                // cout << mutate(input, i, ch) << endl;
                solutions.push_back(mutate(input, static_cast<int>(i), ch));
            }
        }
    }

    for (size_t i = 0; i < input.size(); i++)
    {
        for (auto ch1 : adds[input[i]])
        {
            for (size_t j = 0; j < input.size(); j++)
            {
                for (auto ch2 : subs[input[j]])
                {
                    if (evaluate(mutate(mutate(input, static_cast<int>(i), ch1), static_cast<int>(j), ch2)))
                    {
                        // cout << mutate(mutate(input, i, ch1), j, ch2) << endl;
                        solutions.push_back(mutate(mutate(input, static_cast<int>(i), ch1), static_cast<int>(j), ch2));
                    }
                }
            }
        }
    }
    return solutions;
}

int main()
{
    // Create a window
    // SFML 3: VideoMode takes a Vector2u, not two separate ints
    RenderWindow window(VideoMode({ 1200u, 700u }), "Match Stick Equation Solver");
    window.setPosition(sf::Vector2i(0, 0));
    makeRules();
    // Load the matchstick texture
    Texture matchStickTexture;
    if (!matchStickTexture.loadFromFile("match_stick.png"))
    {
        cerr << "Error loading match_stick.png" << endl;
        return -1; // Error loading image
    }

    // Load font for the input text
    // SFML 3: Font::loadFromFile was renamed to openFromFile
    Font font;
    if (!font.openFromFile("arial.ttf"))
    { // You need to have an arial.ttf font file in your directory
        cerr << "Error loading font" << endl;
        return -1;
    }

    // Create Text objects to display the user's input
    // SFML 3: sf::Text has no default ctor, must be constructed with a font
    Text textBox(font);
    textBox.setCharacterSize(24);
    textBox.setFillColor(Color::White);
    textBox.setPosition({ 50.f, 550.f });     // Position for the text box
    textBox.setString("Enter expression: "); // Initial prompt

    Text textBox2(font);
    textBox2.setCharacterSize(24);
    textBox2.setFillColor(Color::White);
    textBox2.setPosition({ 50.f, 250.f });    // Position for the text box
    textBox2.setString("Solution: ");        // Initial prompt

    Text textBox3(font);
    textBox3.setCharacterSize(24);
    textBox3.setFillColor(Color::Red);
    textBox3.setPosition({ 50.f, 300.f });    // Position for the text box
    textBox3.setString("There is no solution for the given expression."); // Initial prompt

    string expression; // To hold user input

    // Run the main loop
    vector<string> ans;
    bool flag = false;
    while (window.isOpen())
    {
        // SFML 3: pollEvent() returns std::optional<sf::Event>
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            // SFML 3: Keyboard::Enter -> Keyboard::Key::Enter
            if (Keyboard::isKeyPressed(Keyboard::Key::Enter))
            {
                cout << "All Possible Solutions for equation " << expression << " are below:" << endl;
                ans = solve(expression);
                for (auto x : ans)
                {
                    cout << x << endl;
                }
                flag = true;
            }

            // Capture text input
            // SFML 3: use event->getIf<sf::Event::TextEntered>() instead of event.text
            if (const auto* textEntered = event->getIf<sf::Event::TextEntered>())
            {
                if (textEntered->unicode == '\b')
                { // Handle backspace
                    if (!expression.empty())
                    {
                        expression.pop_back();
                    }
                    flag = false;
                }
                else if (textEntered->unicode < 128)
                {
                    char enteredChar = (char)(textEntered->unicode);
                    // Allow digits and operators (+, -, =)
                    if (isdigit(enteredChar) || enteredChar == '+' || enteredChar == '-' || enteredChar == '=')
                    {
                        expression += enteredChar;
                        flag = false;
                    }
                }
                textBox.setString("Enter expression: " + expression); // Update the text box display
            }
        }
        // Clear the window
        window.clear(Color::Black);

        // Draw the text box
        window.draw(textBox);
        // Draw each character in the expression (digits or operators)
        Vector2f startPosition(0.f, 5.f); // Start drawing characters from this position
        float spacing = 150.f;            // Spacing between characters
        int cnt = 0;
        for (size_t i = 0; i < expression.size(); ++i)
        {
            char character = expression[i]; // Get the current character
            cnt += drawCharacter(window, character, startPosition + Vector2f(cnt * spacing, 0.f), matchStickTexture);
        }
        if (flag)
        {
            window.draw(textBox2);

            Vector2f startPosition1(0.f, 300.f); // Start drawing characters from this position
            cnt = 0;
            for (size_t i = 0; ans.size() && i < ans[0].size(); ++i)
            {
                char character = ans[0][i]; // Get the current character
                cnt += drawCharacter(window, character, startPosition1 + Vector2f(cnt * spacing, 0.f), matchStickTexture);
            }
            if (ans.size() == 0)
            {
                window.draw(textBox3);
            }
        }
        window.display();
    }

    return 0;
}
#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>
#include <algorithm>
#include <optional>
#include "Circle.hpp"

int main()
{
    sf::RenderWindow window(sf::VideoMode({960, 600}), "Scene editor");
    window.setFramerateLimit(60);

    if (!ImGui::SFML::Init(window))
        return 1;

    Circle circle;
    sf::Clock clock;

    while (window.isOpen())
    {
        std::optional<sf::Vector2i> click;

        while (const auto event = window.pollEvent())
        {
            ImGui::SFML::ProcessEvent(window, *event);

            const auto* press = event->getIf<sf::Event::MouseButtonPressed>();
            if (press && press->button == sf::Mouse::Button::Left)
                click = press->position;

            if (event->is<sf::Event::Closed>())
                window.close();
        }

        if (!window.isOpen())
            break;

        ImGui::SFML::Update(window, clock.restart());

        if (click && circle.visible && !ImGui::GetIO().WantCaptureMouse && click->x >= 306)
        {
            const auto point = window.mapPixelToCoords(*click);
            circle.x = std::clamp(point.x, 400.f, 850.f);
            circle.y = std::clamp(point.y, 80.f, 520.f);
        }

        ImGui::SetNextWindowPos(ImVec2(12, 12));
        ImGui::SetNextWindowSize(ImVec2(284, 280));
        const auto flags = ImGuiWindowFlags_NoMove |
                           ImGuiWindowFlags_NoResize |
                           ImGuiWindowFlags_NoCollapse;

        if (ImGui::Begin("Circle editor", nullptr, flags))
        {
            ImGui::SliderFloat("X", &circle.x, 400.f, 850.f, "%.1f", ImGuiSliderFlags_AlwaysClamp);
            ImGui::SliderFloat("Y", &circle.y, 80.f, 520.f, "%.1f", ImGuiSliderFlags_AlwaysClamp);
            ImGui::SliderFloat("Radius", &circle.radius, 10.f, 80.f, "%.1f", ImGuiSliderFlags_AlwaysClamp);
            ImGui::ColorEdit3("Fill", circle.rgb);
            ImGui::Checkbox("Visible", &circle.visible);

            if (ImGui::Button("Reset"))
            {
                circle.x = 610.f;
                circle.y = 295.f;
                circle.radius = 42.f;
                circle.rgb[0] = 0.30f;
                circle.rgb[1] = 0.72f;
                circle.rgb[2] = 0.95f;
                circle.visible = true;
            }
        }
        ImGui::End();

        window.clear(sf::Color(24, 28, 38));
        circle.draw(window);
        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown(window);
    return 0;
}

#ifndef HUD_HPP
#define HUD_HPP

#include "AssetManager.hpp"
#include "OrderManager.hpp"

#include <SFML/Graphics.hpp>
#include <string>

class HUD
{
public:
    void update(float dt);
    void showDeliveryFeedback(const DeliveryResult &result);
    void clearFeedback();

    void render(sf::RenderWindow &window,
                const AssetManager &assets,
                const OrderManager &orderManager) const;

private:
    void renderOrderBar(sf::RenderWindow &window,
                        const AssetManager &assets,
                        const OrderManager &orderManager) const;
    void renderOrderCard(sf::RenderWindow &window,
                         const AssetManager &assets,
                         const ActiveOrder &order,
                         float left,
                         float top) const;
    void renderDishPreview(sf::RenderWindow &window,
                           const AssetManager &assets,
                           const Setting::RecipeConfig &recipe,
                           sf::Vector2f center,
                           float size) const;
    void renderStatusPanel(sf::RenderWindow &window,
                           const AssetManager &assets,
                           const OrderManager &orderManager) const;
    void renderSatisfactionIcons(sf::RenderWindow &window,
                                 int satisfaction,
                                 float left,
                                 float top) const;
    void renderEndOverlay(sf::RenderWindow &window,
                          const AssetManager &assets,
                          const OrderManager &orderManager) const;

    static void drawCenteredSprite(sf::RenderWindow &window,
                                   const sf::Texture &texture,
                                   sf::Vector2f center,
                                   float size);
    static void drawCenteredText(sf::RenderWindow &window,
                                 const sf::Font &font,
                                 const std::string &content,
                                 unsigned int charSize,
                                 sf::Color color,
                                 sf::Vector2f center,
                                 bool bold = false);
    static void drawStar(sf::RenderWindow &window,
                         sf::Vector2f center,
                         float outerRadius,
                         float innerRadius,
                         sf::Color fillColor,
                         sf::Color outlineColor);
    static sf::Color urgencyToColor(OrderUrgency urgency);
    static std::string formatTime(float seconds);

    std::string feedbackMessage_;
    sf::Color feedbackColor_ = sf::Color::White;
    float feedbackTimer_ = 0.0f;
};

#endif
#include "HUD.hpp"
#include "Config.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <numbers>
#include <sstream>

namespace
{
    constexpr float HUD_BAR_HEIGHT = 196.0f;
    constexpr float HUD_DIVIDER_HEIGHT = 4.0f;

    constexpr float CARD_START_X = 16.0f;
    constexpr float CARD_START_Y = 14.0f;
    constexpr float CARD_WIDTH = 168.0f;
    constexpr float CARD_HEIGHT = 168.0f;
    constexpr float CARD_GAP = 12.0f;
    constexpr float CARD_BORDER = 2.0f;

    constexpr float CARD_TITLE_OFFSET_Y = 16.0f;
    constexpr float CARD_DISH_OFFSET_Y = 66.0f;
    constexpr float CARD_DISH_SIZE = 58.0f;
    constexpr float CARD_ICONS_OFFSET_Y = 118.0f;
    constexpr float CARD_MINI_ICON_SIZE = 24.0f;
    constexpr float CARD_MINI_ICON_STEP = 28.0f;
    constexpr float CARD_BAR_MARGIN_X = 12.0f;
    constexpr float CARD_BAR_OFFSET_Y = 144.0f;
    constexpr float CARD_BAR_HEIGHT = 14.0f;

    constexpr float STATUS_LEFT = 744.0f;
    constexpr float STATUS_TOP = 14.0f;
    constexpr float STATUS_WIDTH = 264.0f;
    constexpr float STATUS_HEIGHT = 168.0f;
    constexpr float STATUS_PAD_X = 16.0f;

    constexpr int SATISFACTION_ICON_COUNT = 5;
    constexpr float STAR_OUTER_RADIUS = 13.0f;
    constexpr float STAR_INNER_RADIUS = 6.0f;
    constexpr float STAR_STEP_X = 34.0f;
    constexpr int STAR_VERTICES = 10;

    constexpr float FEEDBACK_DURATION = 2.5f;
    constexpr float LOW_SHIFT_TIME_WARNING = 30.0f;

    constexpr float END_MODAL_WIDTH = 520.0f;
    constexpr float END_MODAL_HEIGHT = 280.0f;

    const sf::Color HUD_BG_COLOR(24, 26, 36);
    const sf::Color HUD_DIVIDER_COLOR(70, 76, 100);
    const sf::Color CARD_BG_COLOR(42, 45, 60);
    const sf::Color CARD_BORDER_COLOR(95, 102, 130);
    const sf::Color TIMER_BG_COLOR(22, 24, 32);

    const sf::Color STATUS_BG_COLOR(36, 39, 54);
    const sf::Color STATUS_BORDER_COLOR(90, 96, 125);

    const sf::Color GREEN_COLOR(65, 205, 95);
    const sf::Color YELLOW_COLOR(240, 195, 50);
    const sf::Color RED_COLOR(230, 65, 55);
    const sf::Color MUTED_TEXT_COLOR(175, 180, 200);
    const sf::Color STAR_EMPTY_COLOR(62, 66, 86);
    const sf::Color STAR_OUTLINE_COLOR(220, 225, 240);

    const sf::Color OVERLAY_BACKDROP_COLOR(12, 14, 22, 195);
    const sf::Color MODAL_BG_COLOR(34, 37, 50);
}

void HUD::update(float dt)
{
    if (feedbackTimer_ > 0.0f)
    {
        feedbackTimer_ = std::max(0.0f, feedbackTimer_ - dt);
        if (feedbackTimer_ == 0.0f)
        {
            feedbackMessage_.clear();
        }
    }
}

void HUD::showDeliveryFeedback(const DeliveryResult &result)
{
    std::ostringstream msg;
    if (result.matched)
    {
        msg << "+" << result.scoreDelta << " pts  |  +" << result.satisfactionDelta << "%";
        if (result.speedBonus)
        {
            msg << " FAST!";
        }
        feedbackColor_ = GREEN_COLOR;
    }
    else
    {
        msg << "Wrong order! " << result.satisfactionDelta << "%";
        feedbackColor_ = RED_COLOR;
    }
    feedbackMessage_ = msg.str();
    feedbackTimer_ = FEEDBACK_DURATION;
}

void HUD::clearFeedback()
{
    feedbackMessage_.clear();
    feedbackTimer_ = 0.0f;
}

void HUD::render(sf::RenderWindow &window,
                 const AssetManager &assets,
                 const OrderManager &orderManager) const
{
    sf::RectangleShape barBg({static_cast<float>(Setting::WINDOW_WIDTH), HUD_BAR_HEIGHT});
    barBg.setPosition({0.0f, 0.0f});
    barBg.setFillColor(HUD_BG_COLOR);
    window.draw(barBg);

    sf::RectangleShape divider({static_cast<float>(Setting::WINDOW_WIDTH), HUD_DIVIDER_HEIGHT});
    divider.setPosition({0.0f, HUD_BAR_HEIGHT});
    divider.setFillColor(HUD_DIVIDER_COLOR);
    window.draw(divider);

    renderOrderBar(window, assets, orderManager);
    renderStatusPanel(window, assets, orderManager);

    if (orderManager.getGameState() != GameState::Playing)
    {
        renderEndOverlay(window, assets, orderManager);
    }
}

void HUD::renderOrderBar(sf::RenderWindow &window,
                         const AssetManager &assets,
                         const OrderManager &orderManager) const
{
    const auto &orders = orderManager.getActiveOrders();
    if (orders.empty())
    {
        drawCenteredText(window, assets.getFont(), "Waiting for new orders...",
                         20, MUTED_TEXT_COLOR, {370.0f, 98.0f});
        return;
    }

    for (std::size_t i = 0; i < orders.size(); ++i)
    {
        float left = CARD_START_X + static_cast<float>(i) * (CARD_WIDTH + CARD_GAP);
        renderOrderCard(window, assets, orders[i], left, CARD_START_Y);
    }
}

void HUD::renderOrderCard(sf::RenderWindow &window,
                          const AssetManager &assets,
                          const ActiveOrder &order,
                          float left,
                          float top) const
{
    sf::Color urgencyColor = urgencyToColor(order.getUrgency());

    sf::RectangleShape card({CARD_WIDTH, CARD_HEIGHT});
    card.setPosition({left, top});
    card.setFillColor(CARD_BG_COLOR);
    card.setOutlineColor(order.getUrgency() == OrderUrgency::Red ? RED_COLOR : CARD_BORDER_COLOR);
    card.setOutlineThickness(CARD_BORDER);
    window.draw(card);

    drawCenteredText(window, assets.getFont(), order.recipe.name,
                     15, sf::Color::White,
                     {left + CARD_WIDTH * 0.5f, top + CARD_TITLE_OFFSET_Y}, true);

    renderDishPreview(window, assets, order.recipe,
                      {left + CARD_WIDTH * 0.5f, top + CARD_DISH_OFFSET_Y},
                      CARD_DISH_SIZE);

    const auto &items = order.recipe.required_items;
    float totalIconsWidth = static_cast<float>(items.size() - 1) * CARD_MINI_ICON_STEP;
    float startIconX = left + CARD_WIDTH * 0.5f - totalIconsWidth * 0.5f;
    for (std::size_t i = 0; i < items.size(); ++i)
    {
        float iconX = startIconX + static_cast<float>(i) * CARD_MINI_ICON_STEP;
        drawCenteredSprite(window, assets.getTexture(items[i]),
                           {iconX, top + CARD_ICONS_OFFSET_Y},
                           CARD_MINI_ICON_SIZE);
    }

    float barWidth = CARD_WIDTH - CARD_BAR_MARGIN_X * 2.0f;
    sf::RectangleShape timerBg({barWidth, CARD_BAR_HEIGHT});
    timerBg.setPosition({left + CARD_BAR_MARGIN_X, top + CARD_BAR_OFFSET_Y});
    timerBg.setFillColor(TIMER_BG_COLOR);
    timerBg.setOutlineColor(CARD_BORDER_COLOR);
    timerBg.setOutlineThickness(1.0f);
    window.draw(timerBg);

    float ratio = order.getTimeRatio();
    if (ratio > 0.0f)
    {
        sf::RectangleShape timerFill({barWidth * ratio, CARD_BAR_HEIGHT});
        timerFill.setPosition({left + CARD_BAR_MARGIN_X, top + CARD_BAR_OFFSET_Y});
        timerFill.setFillColor(urgencyColor);
        window.draw(timerFill);
    }
}

void HUD::renderDishPreview(sf::RenderWindow &window,
                            const AssetManager &assets,
                            const Setting::RecipeConfig &recipe,
                            sf::Vector2f center,
                            float size) const
{
    if (!recipe.ui_texture_key.empty())
    {
        drawCenteredSprite(window, assets.getTexture(recipe.ui_texture_key), center, size);
        return;
    }

    drawCenteredSprite(window, assets.getTexture("plate_clean"), center, size);
    float offset = size * 0.12f;
    float veggieSize = size * 0.62f;
    drawCenteredSprite(window, assets.getTexture("lettuce_chopped"),
                       {center.x - offset, center.y}, veggieSize);
    drawCenteredSprite(window, assets.getTexture("tomato_chopped"),
                       {center.x + offset, center.y}, veggieSize);
}

void HUD::renderStatusPanel(sf::RenderWindow &window,
                            const AssetManager &assets,
                            const OrderManager &orderManager) const
{
    const sf::Font &font = assets.getFont();

    sf::RectangleShape panel({STATUS_WIDTH, STATUS_HEIGHT});
    panel.setPosition({STATUS_LEFT, STATUS_TOP});
    panel.setFillColor(STATUS_BG_COLOR);
    panel.setOutlineColor(STATUS_BORDER_COLOR);
    panel.setOutlineThickness(CARD_BORDER);
    window.draw(panel);

    float remaining = orderManager.getShiftTimeRemaining();
    sf::Color timeColor = (remaining <= LOW_SHIFT_TIME_WARNING) ? RED_COLOR : sf::Color::White;
    sf::Text timeText(font, "TIME:  " + formatTime(remaining), 20);
    timeText.setStyle(sf::Text::Style::Bold);
    timeText.setFillColor(timeColor);
    timeText.setPosition({STATUS_LEFT + STATUS_PAD_X, STATUS_TOP + 10.0f});
    window.draw(timeText);

    sf::Text scoreText(font, "SCORE: " + std::to_string(orderManager.getScore()), 20);
    scoreText.setStyle(sf::Text::Style::Bold);
    scoreText.setFillColor(YELLOW_COLOR);
    scoreText.setPosition({STATUS_LEFT + STATUS_PAD_X, STATUS_TOP + 40.0f});
    window.draw(scoreText);

    int satisfaction = orderManager.getSatisfaction();
    sf::Text satLabel(font, "SATISFACTION: " + std::to_string(satisfaction) + "%", 15);
    satLabel.setFillColor(sf::Color::White);
    satLabel.setPosition({STATUS_LEFT + STATUS_PAD_X, STATUS_TOP + 74.0f});
    window.draw(satLabel);

    renderSatisfactionIcons(window, satisfaction, STATUS_LEFT + 34.0f, STATUS_TOP + 112.0f);

    if (!feedbackMessage_.empty())
    {
        drawCenteredText(window, font, feedbackMessage_, 14, feedbackColor_,
                         {STATUS_LEFT + STATUS_WIDTH * 0.5f, STATUS_TOP + 148.0f}, true);
    }
    else
    {
        drawCenteredText(window, font, "WASD: Move | Space: Use | F: Work",
                         12, MUTED_TEXT_COLOR,
                         {STATUS_LEFT + STATUS_WIDTH * 0.5f, STATUS_TOP + 148.0f});
    }
}

void HUD::renderSatisfactionIcons(sf::RenderWindow &window,
                                  int satisfaction,
                                  float left,
                                  float top) const
{
    int filledUnits = 0;
    if (satisfaction > 0)
    {
        filledUnits = std::clamp((satisfaction + 19) / 20, 1, SATISFACTION_ICON_COUNT);
    }

    sf::Color activeColor = GREEN_COLOR;
    if (satisfaction <= 20)
    {
        activeColor = RED_COLOR;
    }
    else if (satisfaction <= 50)
    {
        activeColor = YELLOW_COLOR;
    }

    for (int i = 0; i < SATISFACTION_ICON_COUNT; ++i)
    {
        sf::Vector2f center{left + static_cast<float>(i) * STAR_STEP_X, top};
        sf::Color fill = (i < filledUnits) ? activeColor : STAR_EMPTY_COLOR;
        drawStar(window, center, STAR_OUTER_RADIUS, STAR_INNER_RADIUS, fill, STAR_OUTLINE_COLOR);
    }
}

void HUD::renderEndOverlay(sf::RenderWindow &window,
                           const AssetManager &assets,
                           const OrderManager &orderManager) const
{
    const sf::Font &font = assets.getFont();
    bool won = orderManager.getGameState() == GameState::Won;
    sf::Color accent = won ? GREEN_COLOR : RED_COLOR;

    sf::RectangleShape backdrop({static_cast<float>(Setting::WINDOW_WIDTH),
                                 static_cast<float>(Setting::WINDOW_HEIGHT)});
    backdrop.setPosition({0.0f, 0.0f});
    backdrop.setFillColor(OVERLAY_BACKDROP_COLOR);
    window.draw(backdrop);

    float centerX = static_cast<float>(Setting::WINDOW_WIDTH) * 0.5f;
    float centerY = static_cast<float>(Setting::WINDOW_HEIGHT) * 0.5f;

    sf::RectangleShape modal({END_MODAL_WIDTH, END_MODAL_HEIGHT});
    modal.setOrigin({END_MODAL_WIDTH * 0.5f, END_MODAL_HEIGHT * 0.5f});
    modal.setPosition({centerX, centerY});
    modal.setFillColor(MODAL_BG_COLOR);
    modal.setOutlineColor(accent);
    modal.setOutlineThickness(3.0f);
    window.draw(modal);

    std::string heading = won ? "SHIFT COMPLETE - YOU WIN!" : "GAME OVER";
    drawCenteredText(window, font, heading, 30, accent, {centerX, centerY - 82.0f}, true);

    std::string subline = won
                              ? "Students are happy with the cafeteria!"
                              : "Student satisfaction dropped to 0%!";
    drawCenteredText(window, font, subline, 18, sf::Color::White, {centerX, centerY - 34.0f});

    drawCenteredText(window, font,
                     "Final Satisfaction: " + std::to_string(orderManager.getSatisfaction()) + "%",
                     22, YELLOW_COLOR, {centerX, centerY + 12.0f}, true);

    drawCenteredText(window, font,
                     "Total Score: " + std::to_string(orderManager.getScore()),
                     20, sf::Color::White, {centerX, centerY + 48.0f});

    drawCenteredText(window, font, "Press R to Play Again  |  Press ESC to Exit",
                     16, MUTED_TEXT_COLOR, {centerX, centerY + 102.0f});
}

void HUD::drawCenteredSprite(sf::RenderWindow &window,
                             const sf::Texture &texture,
                             sf::Vector2f center,
                             float size)
{
    sf::Sprite sprite(texture);
    sf::Vector2u texSize = texture.getSize();
    sprite.setOrigin({static_cast<float>(texSize.x) * 0.5f,
                      static_cast<float>(texSize.y) * 0.5f});
    sprite.setScale({size / static_cast<float>(texSize.x),
                     size / static_cast<float>(texSize.y)});
    sprite.setPosition(center);
    window.draw(sprite);
}

void HUD::drawCenteredText(sf::RenderWindow &window,
                           const sf::Font &font,
                           const std::string &content,
                           unsigned int charSize,
                           sf::Color color,
                           sf::Vector2f center,
                           bool bold)
{
    sf::Text text(font, content, charSize);
    if (bold)
    {
        text.setStyle(sf::Text::Style::Bold);
    }
    text.setFillColor(color);
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x * 0.5f,
                    bounds.position.y + bounds.size.y * 0.5f});
    text.setPosition(center);
    window.draw(text);
}

void HUD::drawStar(sf::RenderWindow &window,
                   sf::Vector2f center,
                   float outerRadius,
                   float innerRadius,
                   sf::Color fillColor,
                   sf::Color outlineColor)
{
    sf::ConvexShape star(STAR_VERTICES);
    constexpr float START_ANGLE = -std::numbers::pi_v<float> * 0.5f;
    constexpr float ANGLE_STEP = std::numbers::pi_v<float> / 5.0f;

    for (int i = 0; i < STAR_VERTICES; ++i)
    {
        float radius = (i % 2 == 0) ? outerRadius : innerRadius;
        float angle = START_ANGLE + static_cast<float>(i) * ANGLE_STEP;
        star.setPoint(static_cast<std::size_t>(i), {center.x + radius * std::cos(angle),
                                                    center.y + radius * std::sin(angle)});
    }

    star.setFillColor(fillColor);
    star.setOutlineColor(outlineColor);
    star.setOutlineThickness(1.2f);
    window.draw(star);
}

sf::Color HUD::urgencyToColor(OrderUrgency urgency)
{
    switch (urgency)
    {
    case OrderUrgency::Green:
        return GREEN_COLOR;
    case OrderUrgency::Yellow:
        return YELLOW_COLOR;
    case OrderUrgency::Red:
        return RED_COLOR;
    }
    return GREEN_COLOR;
}

std::string HUD::formatTime(float seconds)
{
    int totalSeconds = std::max(0, static_cast<int>(std::ceil(seconds)));
    int mins = totalSeconds / 60;
    int secs = totalSeconds % 60;

    std::ostringstream out;
    out << std::setw(2) << std::setfill('0') << mins
        << ":" << std::setw(2) << std::setfill('0') << secs;
    return out.str();
}
#include "scoreboard.hpp"

ScoreBoard::ScoreBoard(RenderWindow &window) : heart(heart_texture), text(font) {
    if (!font.openFromFile(SCORE_BOARD_FONT_FILENAME)) {
        cerr << "Could not load scoreboard font\n";
    }
    if (!heart_texture.loadFromFile(HEART_FILENAME)) {
        cerr << "Could not load heart.png\n";
    }
    Vector2u tex_size = heart_texture.getSize();
    heart.setScale(Vector2f(HEART_SIZE / tex_size.x, HEART_SIZE / tex_size.y));
    heart.setPosition(Vector2f(window.getSize().x - (SHOP_WIDTH - SHOP_WIDTH / 25), SCORE_BOARD_HEIGHT - 1.5 * HEART_SIZE));

    board.setSize(Vector2f(SHOP_WIDTH, SCORE_BOARD_HEIGHT));
    board.setPosition(Vector2f(window.getSize().x - SHOP_WIDTH, 0));
    board.setFillColor(SCOREBOARD_COLOR);
    board.setOutlineThickness(SCOREBOARD_OUTLINE);
    board.setOutlineColor(Color::Black);

    createText(text, font, 25, Color::Black);
}

void ScoreBoard::drawScoreBoard(RenderWindow &window, PlayerStats player_stats) {
    FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(Vector2f(textBounds.position.x + textBounds.size.x / 2.f, textBounds.position.y + textBounds.size.y / 2.f));
    text.setPosition(Vector2f(window.getSize().x - SHOP_WIDTH / 2, SHOP_WIDTH / 5));
    text.setString("Round  " + to_string(player_stats.round) + "\nMoney:   " + to_string(player_stats.money));

    RectangleShape healthBarBackground(Vector2f(HEALTHBAR_LENGTH, HEALTHBAR_WIDTH));
    healthBarBackground.setFillColor(HB_BACKGROUND_COLOR);
    FloatRect bounds = heart.getGlobalBounds();
    healthBarBackground.setPosition(Vector2f(window.getSize().x - SHOP_WIDTH + 1.5 * HEART_SIZE, bounds.position.y + bounds.size.x / 2 - HEALTHBAR_WIDTH / 2));
    healthBarBackground.setOutlineThickness(HB_OUTLINE);
    healthBarBackground.setOutlineColor(Color::Black);

    RectangleShape healthBar(Vector2f((player_stats.health / MAX_HEALTH) * HEALTHBAR_LENGTH, HEALTHBAR_WIDTH));
    healthBar.setFillColor(HB_COLOR);
    Vector2f rectPos = healthBarBackground.getPosition();
    healthBar.setPosition(rectPos);

    window.draw(board);
    window.draw(text);
    window.draw(heart);
    window.draw(healthBarBackground);
    window.draw(healthBar);
}
// Copyright 2025 William Nosike
#include "Sokoban.hpp"
#include <vector>
#include <fstream>

namespace SB {

// Cell types for the game grid
enum class CellType {
    Empty,       // '.'
    Wall,        // '#'
    Box,         // 'A'
    Storage,     // 'a'
    BoxStorage,  // '1'
    Player       // '@'
};

// Implementation details (PIMPL pattern)
struct Sokoban::SokobanImpl {
    unsigned int width;
    unsigned int height;
    sf::Vector2u playerPosition;
    std::vector<CellType> grid;

    // Textures for the game elements
    sf::Texture wallTexture;
    sf::Texture emptyTexture;
    sf::Texture boxTexture;
    sf::Texture storageTexture;
    sf::Texture boxStorageTexture;
    sf::Texture playerTexture;

    // Sprites for drawing
    sf::Sprite wallSprite;
    sf::Sprite emptySprite;
    sf::Sprite boxSprite;
    sf::Sprite storageSprite;
    sf::Sprite boxStorageSprite;
    sf::Sprite playerSprite;

    // Initialize grid dimensions and player position to zero
    SokobanImpl() : width(0), height(0), playerPosition(0, 0) {}

    // Load textures and set up sprites
    bool loadTextures() {
        // Load all required textures from the sokoban directory
        wallTexture.loadFromFile("sokoban/block_06.png");
        emptyTexture.loadFromFile("sokoban/ground_01.png");
        boxTexture.loadFromFile("sokoban/crate_03.png");
        storageTexture.loadFromFile("sokoban/ground_04.png");
        boxStorageTexture.loadFromFile("sokoban/crate_03.png");
        playerTexture.loadFromFile("sokoban/player_05.png");

        // Setup sprites with the loaded textures
        wallSprite.setTexture(wallTexture);
        emptySprite.setTexture(emptyTexture);
        boxSprite.setTexture(boxTexture);
        storageSprite.setTexture(storageTexture);
        boxStorageSprite.setTexture(boxStorageTexture);
        playerSprite.setTexture(playerTexture);

        return true;
    }

    // Get cell type at (x,y) - uses 1D vector with 2D access pattern
    CellType getCell(unsigned int x, unsigned int y) const {
        return grid[x + y * width];
    }

    // Set cell type at (x,y)
    void setCell(unsigned int x, unsigned int y, CellType type) {
        grid[x + y * width] = type;
    }
};

// Default constructor
Sokoban::Sokoban() : pImpl(std::make_unique<SokobanImpl>()) {
    pImpl->loadTextures();
}

// Constructor that loads a level from a file
Sokoban::Sokoban(const std::string& filename) : pImpl(std::make_unique<SokobanImpl>()) {
    pImpl->loadTextures();

    std::ifstream file(filename);
    file >> *this;  // Parse level file using >> operator
    file.close();
}

// Default destructor (unique_ptr handles cleanup automatically)
Sokoban::~Sokoban() = default;

// Get level height in pixels
unsigned int Sokoban::pixelHeight() const {
    return height() * TILE_SIZE;
}

// Get level width in pixels
unsigned int Sokoban::pixelWidth() const {
    return width() * TILE_SIZE;
}

// Get level height in grid cells
unsigned int Sokoban::height() const {
    return pImpl->height;
}

// Get level width in grid cells
unsigned int Sokoban::width() const {
    return pImpl->width;
}

// Get player position
sf::Vector2u Sokoban::playerLoc() const {
    return pImpl->playerPosition;
}

// Check if player has won the level
bool Sokoban::isWon() const {
    // part B
    return false;
}

// Move player in the specified direction
void Sokoban::movePlayer(Direction dir) {
    // part B
}

// Reset level to initial state
void Sokoban::reset() {
    // To be implemented
}

// Draw the game grid
void Sokoban::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    for (unsigned int y = 0; y < pImpl->height; ++y) {
        for (unsigned int x = 0; x < pImpl->width; ++x) {
            // Position for the current tile
            sf::Vector2f position(static_cast<float>(x * TILE_SIZE),
                                static_cast<float>(y * TILE_SIZE));

            // Draw the appropriate sprite based on cell type
            switch (pImpl->getCell(x, y)) {
                case CellType::Empty:
                    // Draw empty floor tile
                    pImpl->emptySprite.setPosition(position);
                    target.draw(pImpl->emptySprite, states);
                    break;
                case CellType::Wall:
                    // Draw wall tile
                    pImpl->wallSprite.setPosition(position);
                    target.draw(pImpl->wallSprite, states);
                    break;
                case CellType::Box:
                    // Draw floor with box on top
                    pImpl->emptySprite.setPosition(position);
                    target.draw(pImpl->emptySprite, states);
                    pImpl->boxSprite.setPosition(position);
                    target.draw(pImpl->boxSprite, states);
                    break;
                case CellType::Storage:
                    // Draw storage location
                    pImpl->storageSprite.setPosition(position);
                    target.draw(pImpl->storageSprite, states);
                    break;
                case CellType::BoxStorage:
                    // Draw storage location with box on top
                    pImpl->storageSprite.setPosition(position);
                    target.draw(pImpl->storageSprite, states);
                    pImpl->boxStorageSprite.setPosition(position);
                    target.draw(pImpl->boxStorageSprite, states);
                    break;
                case CellType::Player:
                    // Player is drawn separately
                    pImpl->emptySprite.setPosition(position);
                    target.draw(pImpl->emptySprite, states);
                    break;
            }

            // Draw the player if this is the player's position
            if (pImpl->playerPosition.x == x && pImpl->playerPosition.y == y) {
                pImpl->playerSprite.setPosition(position);
                target.draw(pImpl->playerSprite, states);
            }
        }
    }
}

// Output operator - writes game state to stream
std::ostream& operator<<(std::ostream& out, const Sokoban& s) {
    out << s.height() << " " << s.width() << std::endl;

    for (unsigned int y = 0; y < s.height(); ++y) {
        for (unsigned int x = 0; x < s.width(); ++x) {
            // Convert internal representation back to character for output
            CellType cellType = s.pImpl->getCell(x, y);
            char symbol;

            if (s.playerLoc().x == x && s.playerLoc().y == y) {
                symbol = '@';  // Player position
            } else {
                // Convert cell type to corresponding character
                switch (cellType) {
                    case CellType::Empty:
                        symbol = '.';
                        break;
                    case CellType::Wall:
                        symbol = '#';
                        break;
                    case CellType::Box:
                        symbol = 'A';
                        break;
                    case CellType::Storage:
                        symbol = 'a';
                        break;
                    case CellType::BoxStorage:
                        symbol = '1';
                        break;
                    default:
                        symbol = '.';
                }
            }
            out << symbol;
        }
        out << std::endl;
    }

    return out;
}

// Input operator - reads game state from stream
std::istream& operator>>(std::istream& in, Sokoban& s) {
    unsigned int height, width;
    in >> height >> width;

    // Consume the newline after the dimensions
    in.ignore();

    // Resize and clear the grid
    s.pImpl->height = height;
    s.pImpl->width = width;
    s.pImpl->grid.resize(width * height, CellType::Empty);

    // Read the grid layout
    for (unsigned int y = 0; y < height; ++y) {
        std::string line;
        std::getline(in, line);

        for (unsigned int x = 0; x < width; ++x) {
            char symbol = line[x];

            // Convert character to corresponding cell type
            switch (symbol) {
                case '.':
                    s.pImpl->setCell(x, y, CellType::Empty);
                    break;
                case '#':
                    s.pImpl->setCell(x, y, CellType::Wall);
                    break;
                case 'A':
                    s.pImpl->setCell(x, y, CellType::Box);
                    break;
                case 'a':
                    s.pImpl->setCell(x, y, CellType::Storage);
                    break;
                case '1':
                    s.pImpl->setCell(x, y, CellType::BoxStorage);
                    break;
                case '@':
                    // Player position is stored separately from the grid
                    s.pImpl->setCell(x, y, CellType::Empty);
                    s.pImpl->playerPosition = sf::Vector2u(x, y);
                    break;
                default:
                    s.pImpl->setCell(x, y, CellType::Empty);  // Default to empty floor
            }
        }
    }

    return in;
}

}  // namespace SB

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

#include<cstdlib>
using namespace std;
using namespace sf;

// Constants
const int resolutionX = 960;
const int resolutionY = 640;
const int boxPixelsX = 32;
const int boxPixelsY = 32;
const int gameRows = resolutionX / boxPixelsX;
const int gameColumns = resolutionY / boxPixelsY;

// Function declarations
void drawPlayer(RenderWindow& window, float& player_x, float& player_y, Sprite& playerSprite);
void moveBullet(float& bullet_y, bool& bullet_exists, Clock& bulletClock);
void drawBullet(RenderWindow& window, float& bullet_x, float& bullet_y, Sprite& bulletSprite);
void movePlayer(float& player_x, bool& moveLeft, bool& moveRight, float& keyTime);
void drawSprayCanStatus(RenderWindow& window, int remainingSprays[3]);
void moveBee(int& bee_x, int& bee_y, bool& bee_direction, bool& bee_exists, 
             bool& is_killer_bee, Sprite& beeSprite, 
             Texture& normalTexture, Texture& flippedTexture, 
             Texture& killerNormalTexture, Texture& killerFlippedTexture, 
             Clock& beeClock);
void drawBee(RenderWindow& window, int bee_x, int bee_y, Sprite& beeSprite);
void checkBulletBeeCollision(float& bullet_x, float& bullet_y, bool& bullet_exists, 
                              int bee_x[], int bee_y[], bool bee_exists[], 
                              bool is_killer_bee[], Sprite& bulletSprite, 
                              int honeycomb_x[], int honeycomb_y[], bool honeycomb_exists[],
                              Sprite& honeycombSprite, Sprite& redhoneycombSprite, Sprite& flowerSprite,
                              const int& maxHoneycombs, const int& numBees, 
                              bool bee_direction[], int& ground_height, bool flower_exists[],
                              int flower_x[], int flower_y[], const int& maxFlowers, float& player_x, 
                              int remainingSprays[], int& flower_creation_count, bool is_honeycomb_killer[],
                              int beehiveX[], int beehiveY[], bool beehiveExists[], 
                              const int& maxBeehives,int& score) ;
                              
            void checkBulletHoneycombCollision(float& bullet_x, float& bullet_y, bool& bullet_exists, 
                                    int honeycomb_x[], int honeycomb_y[], bool honeycomb_exists[], 
                                    Sprite& honeycombSprite, Sprite& redhoneycombSprite, 
                                    const int& maxHoneycombs, bool is_honeycomb_killer[]);
void drawHoneycombs(RenderWindow& window, 
                    int honeycomb_x[], int honeycomb_y[], bool honeycomb_exists[],
                    Sprite& honeycombSprite,Sprite& redhoneycombSprite, const int& maxHoneycombs,bool is_honeycomb_killer[]);
void drawFlowers(RenderWindow& window, 
                 int flower_x[], int flower_y[], bool flower_exists[],
                 Sprite& flowerSprite, const int& maxFlowers, const int& numBees);
void createBeehive(int bee_x[], int bee_y[], int beehiveX[], int beehiveY[], bool beehiveExists[], 
                   const int& numBees, const int& maxBeehives);
void drawBeehive(RenderWindow& window, int beehiveX[], int beehiveY[], bool beehiveExists[], 
                 Sprite& beehiveSprite, const int& maxBeehives);

int main() {
    srand(time(0));

    // Create the game window
    RenderWindow window(VideoMode(resolutionX, resolutionY), "Buzz Bombers", Style::Close | Style::Titlebar);
    window.setPosition(Vector2i(500, 200));

    // Menu variables
    bool inMenu = true; // A flag to check if we're in the menu screen
    
int score = 0;  // Initialize the score

    // Load menu resources
    Texture menuBackgroundTexture;
    if (!menuBackgroundTexture.loadFromFile("Textures/bg3.png")) {
        cout << "Error: Could not load menu background!" << std::endl;
        return -1;
    }
    Sprite menuBackground(menuBackgroundTexture);
/////////
 Texture menuTexture;
    if (!menuTexture.loadFromFile("Textures/bg1.png")) {
        cout << "Error: Could not load menu background!" << std::endl;
        return -1;
    }
    Sprite menu(menuTexture);
    // Load font for menu text
    Font menuFont;
    if (!menuFont.loadFromFile("font/ft.otf")) {
        cout << "Error: Could not load font!" << std::endl;
        return -1;
    }
 Font menuFont1;
    if (!menuFont1.loadFromFile("font1/ft1.ttf")) {
        cout << "Error: Could not load font!" << std::endl;
        return -1;
    }
    // Create text for menu options
    // Create text for menu options
// Create text for menu options
Text scoreText;
scoreText.setFont(menuFont);  // Use the same font you are using for the menu
scoreText.setCharacterSize(30);  // Set appropriate character size
scoreText.setFillColor(Color::White);  // Set color of the score text

Text wlText("BuzzBomber", menuFont1, 80);
wlText.setFillColor(Color::Black);
wlText.setPosition(resolutionX / 2 - 220, resolutionY / 2 - 210);  // Adjust X and Y as needed

Text startText("Start Game", menuFont, 50);
startText.setFillColor(Color::White);

// Manually set the position for "Start Game" text
startText.setPosition(resolutionX / 2 - 150, resolutionY / 2 - 100);  // Adjust X and Y as needed

Text exitText("Exit Game", menuFont, 50);
exitText.setFillColor(Color::White);

// Manually set the position for "Exit Game" text, placed below the start text
exitText.setPosition(resolutionX / 2 - 150, resolutionY / 2 + 10);  // Adjust X and Y as needed

    // Game variables (your existing game code goes here...)
     // Number of bees
    const int numBees = 20;
    const int maxHoneycombs = 60;
    const int maxFlowers = 60;
    int ground_height = resolutionY - 64;  // Height of green ground
    
    // Bee properties
    int bee_x[numBees], bee_y[numBees];
    bool bee_direction[numBees], bee_exists[numBees], is_killer_bee[numBees];
    Clock beeClock[numBees];
    
    // Variables to track the beehive
const int maxBeehives = 10;  // Adjust as needed
int beehiveX[maxBeehives];
int beehiveY[maxBeehives];
bool beehiveExists[maxBeehives] = {false};       // Y position of the beehive
bool beehiveDestroyed = false;  // Whether the beehive is destroyed by spray

    // Honeycomb properties
    int honeycomb_x[maxHoneycombs];
    int honeycomb_y[maxHoneycombs];
    bool honeycomb_exists[maxHoneycombs] = {false};
    // Add this when declaring your arrays, alongside honeycomb_x, honeycomb_y, honeycomb_exists
bool is_honeycomb_killer[maxHoneycombs] = {false};

    // Flower properties
    int flower_x[maxFlowers];
    int flower_y[maxFlowers];
    bool flower_exists[maxFlowers] = {false};
    int flower_creation_count=0;
    // Initialize bees (position, direction, existence, type)
    for (int i = 0; i < numBees; i++) {
        bee_x[i] = rand() % (resolutionX - boxPixelsX); // Random position within screen bounds
        bee_y[i] = rand() % (resolutionY / 3);          // Random height within top third
        bee_direction[i] = rand() % 2;                 // Random direction
        bee_exists[i] = true;
        
        // Probability of killer bee increases with index
        is_killer_bee[i] = (rand() % 100) < (i * 5);   // Increases chance of killer bee
    }

    // Load and play background music
    Music bgMusic;
    if (!bgMusic.openFromFile("Music/Music3.ogg")) {
        cout << "Error: Could not load music file!" << endl;
        return -1;
    }
    bgMusic.setVolume(50);
    bgMusic.setLoop(true);
    bgMusic.play();

    // Load player texture 
    Texture playerTexture;
    if (!playerTexture.loadFromFile("Textures/spray.png")) {
        cout << "Error: Could not load player texture!" << endl;
        return -1;
    }
    Sprite playerSprite(playerTexture);
    playerSprite.setScale(1.0f, 1.0f);

    // Player initial position
    float player_x = (gameRows / 2) * boxPixelsX;
    float player_y = (gameColumns - 4) * boxPixelsY;

    // Load bullet teAxture
    Texture bulletTexture;
    if (!bulletTexture.loadFromFile("Textures/bullet.png")) {
        cout << "Error: Could not load bullet texture!" << endl;
        return -1;
    }
    Sprite bulletSprite(bulletTexture);
    bulletSprite.setScale(3.0f, 3.0f);

    // Load bee textures (worker and killer)
    Texture beeTextureNormal, beeTextureFlipped;
    Texture killerBeeTextureNormal, killerBeeTextureFlipped;
    if (!beeTextureNormal.loadFromFile("Textures/Regular_bee.png") || 
        !beeTextureFlipped.loadFromFile("Textures/Regular_bee2.png") ||
        !killerBeeTextureNormal.loadFromFile("Textures/Fast_bee.png") ||
        !killerBeeTextureFlipped.loadFromFile("Textures/Fast_bee2.png")) {
        cout << "Error: Could not load bee textures!" << endl;
        return -1;
    }
    Sprite beeSprite;
    beeSprite.setScale(1.f, 1.f);

     // Load honeycomb and flower textures
    Texture honeycombTexture, flowerTexture ,redhoneycombTexture,beehiveTexture;
    if (!honeycombTexture.loadFromFile("Textures/honeycomb.png") ||
        !flowerTexture.loadFromFile("Textures/obstacles.png")||
        !redhoneycombTexture.loadFromFile("Textures/honeycomb_red.png")||
        !beehiveTexture.loadFromFile("Textures/hive.png")) {
        cout << "Error: Could not load textures!" << endl;
        return -1;
    }
    Sprite honeycombSprite(honeycombTexture);
    honeycombSprite.setScale(1.0f, 1.0f);
    
    Sprite beehiveSprite(beehiveTexture);
    beehiveSprite.setScale(1.0f, 1.0f);
    
     Sprite redhoneycombSprite(redhoneycombTexture);
    redhoneycombSprite.setScale(1.0f, 1.0f);
    
    Sprite flowerSprite(flowerTexture);
    flowerSprite.setScale(2.0f, 2.0f);
        
    // Bullet properties
    float bullet_x = player_x;
    float bullet_y = player_y;
    bool bullet_exists = false;

    Clock bulletClock;

    // Ground rectangle
    RectangleShape groundRectangle(Vector2f(resolutionX, 64));
    groundRectangle.setPosition(0, resolutionY - 64);
    groundRectangle.setFillColor(Color::Green);

    // Flags for movement
    bool moveLeft = false;
    bool moveRight = false;

    // Key delay handling
    float keyTime = 0.0f;
    Clock keyClock;

    // Spray can variables
    int totalSprays = 56 * 3;  // 56 sprays per can, 3 cans in total
    int spraysUsed = 0;         // Track the sprays used
    int remainingSprays[3] = {56, 56, 56};  // 3 cans, each starts with 56 sprays

    // Bee, bullet, player, and other game variables

    while (window.isOpen()) {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed) {
                window.close();
            }

            if (inMenu) {
                // Check for mouse clicks on the menu
                if (e.type == Event::MouseButtonPressed) {
                    if (e.mouseButton.button == Mouse::Left) {
                        // Check if Start Game is clicked
                        if (e.mouseButton.x >= startText.getPosition().x &&
                            e.mouseButton.x <= startText.getPosition().x + startText.getGlobalBounds().width &&
                            e.mouseButton.y >= startText.getPosition().y &&
                            e.mouseButton.y <= startText.getPosition().y + startText.getGlobalBounds().height) {
                            inMenu = false; // Start the game
                        }

                        // Check if Exit Game is clicked
                        if (e.mouseButton.x >= exitText.getPosition().x &&
                            e.mouseButton.x <= exitText.getPosition().x + exitText.getGlobalBounds().width &&
                            e.mouseButton.y >= exitText.getPosition().y &&
                            e.mouseButton.y <= exitText.getPosition().y + exitText.getGlobalBounds().height) {
                            window.close(); // Exit the game
                        }
                    }
                }
                
            }

            // Handle other game events (movement, shooting, etc.)
            if (e.type == Event::KeyPressed) {
                if (e.key.code == Keyboard::Left) {
                    moveLeft = true;
                }
                if (e.key.code == Keyboard::Right) {
                    moveRight = true;
                }
                if (e.key.code == Keyboard::Space && !bullet_exists) {
                    bullet_exists = true;
                    bullet_x = player_x + 16.0f; // Adjust for player's width
                    bullet_y = player_y - 16.0f; // Position above player
                    spraysUsed++;
                    for (int i = 0; i < 3; i++) {
                        if (remainingSprays[i] > 0) {
                            remainingSprays[i]--;
                            break;
                        }
                    }
                }
            }
            if (e.type == Event::KeyReleased) {
                if (e.key.code == Keyboard::Left) {
                    moveLeft = false;
                }
                if (e.key.code == Keyboard::Right) {
                    moveRight = false;
                }
            }
        }

        // Update key delay and move player
        keyTime += keyClock.restart().asSeconds();
        if (keyTime > 0.2f) {
            movePlayer(player_x, moveLeft, moveRight, keyTime);
        }

        // Move and draw bullet
        if (bullet_exists) {
            moveBullet(bullet_y, bullet_exists, bulletClock);
        }
        
        // Check collisions
        checkBulletBeeCollision(bullet_x, bullet_y,  bullet_exists, 
                               bee_x,  bee_y,  bee_exists, 
                               is_killer_bee, bulletSprite, 
                              honeycomb_x,  honeycomb_y, honeycomb_exists,
                               honeycombSprite, redhoneycombSprite, flowerSprite,
                               maxHoneycombs,  numBees, 
                               bee_direction,  ground_height,  flower_exists,
                               flower_x, flower_y,  maxFlowers,  player_x, 
                               remainingSprays, flower_creation_count,  is_honeycomb_killer,
                               beehiveX,  beehiveY,  beehiveExists, 
                               maxBeehives, score) ;
       
       // In your main game loop
     //if (bullet_exists) {
       //       checkBulletHoneycombCollision(bullet_x, bullet_y, bullet_exists, 
         //                          honeycomb_x, honeycomb_y, honeycomb_exists, 
           //                        honeycombSprite, redhoneycombSprite, 
             //                      maxHoneycombs, is_honeycomb_killer);
               //            }

         //beehive
	createBeehive(bee_x, bee_y, beehiveX, beehiveY, beehiveExists, numBees, maxBeehives);
        // Update score display
scoreText.setString("Score: " + to_string(score));

// Position the score text at the bottom-right corner
scoreText.setPosition(resolutionX - 200, resolutionY - 50);


        window.clear();
        
        if (inMenu) {
            // Display the menu background and buttons
            window.draw(menuBackground);
            window.draw(wlText);
            window.draw(startText);
            window.draw(exitText);
        } else {
        window.draw(menu);
            // Proceed with the game (your main game loop code here)
            // Your existing game loop, e.g., for player, bees, and interactions
 drawPlayer(window, player_x, player_y, playerSprite);

        if (bullet_exists) {
            drawBullet(window, bullet_x, bullet_y, bulletSprite);
        }
        window.draw(groundRectangle);

        // Move and draw bees
        for (int i = 0; i < numBees; i++) {
            if (bee_exists[i]) {
                Sprite individualBeeSprite;
                // Select correct texture based on bee type and direction
                if (is_killer_bee[i]) {
                    individualBeeSprite.setTexture(bee_direction[i] ? 
                        killerBeeTextureFlipped : killerBeeTextureNormal);
                } else {
                    individualBeeSprite.setTexture(bee_direction[i] ? 
                        beeTextureFlipped : beeTextureNormal);
                }
                moveBee(bee_x[i], bee_y[i], bee_direction[i], bee_exists[i], 
                        is_killer_bee[i], individualBeeSprite, 
                        beeTextureNormal, beeTextureFlipped,
                        killerBeeTextureNormal, killerBeeTextureFlipped, 
                        beeClock[i]);
                drawBee(window, bee_x[i], bee_y[i], individualBeeSprite);
            }
        }

        // Draw honeycombs and flowers
        drawHoneycombs(window, honeycomb_x, honeycomb_y, honeycomb_exists, 
                       honeycombSprite,redhoneycombSprite, maxHoneycombs, is_honeycomb_killer);
        drawFlowers(window, flower_x, flower_y, flower_exists, 
                    flowerSprite, maxFlowers, numBees);
                    
       drawBeehive(window, beehiveX, beehiveY, beehiveExists, beehiveSprite, maxBeehives);
                
        drawSprayCanStatus(window, remainingSprays);
        // Draw the score on the window
window.draw(scoreText);
         
        }

        window.display();
    
}
    return 0;
}

///////////////////////////////////////////////////////
///////////////////////////////////////////////////////

  void checkBulletBeeCollision(float& bullet_x, float& bullet_y, bool& bullet_exists, 
                              int bee_x[], int bee_y[], bool bee_exists[], 
                              bool is_killer_bee[], Sprite& bulletSprite, 
                              int honeycomb_x[], int honeycomb_y[], bool honeycomb_exists[],
                              Sprite& honeycombSprite, Sprite& redhoneycombSprite, Sprite& flowerSprite,
                              const int& maxHoneycombs, const int& numBees, 
                              bool bee_direction[], int& ground_height, bool flower_exists[],
                              int flower_x[], int flower_y[], const int& maxFlowers, float& player_x, 
                              int remainingSprays[], int& flower_creation_count, bool is_honeycomb_killer[],
                              int beehiveX[], int beehiveY[], bool beehiveExists[], 
                              const int& maxBeehives,int& score) 
{
    // Check collision for each bee with the bullet
    srand(time(0));
    for (int i = 0; i < numBees; i++) {
        if (bee_exists[i]) {
            // Check if the bee collides with the bullet
            if (bullet_exists && 
                bullet_x < bee_x[i] + boxPixelsX && bullet_x + boxPixelsX > bee_x[i] &&
                bullet_y < bee_y[i] + boxPixelsY && bullet_y + boxPixelsY > bee_y[i]) 
            {
                // Mark the bee as no longer existing (it got hit)
                bee_exists[i] = false;
score+=100;
                // Create a new honeycomb at the bee's position
                if (is_killer_bee[i]) {
                score+=900;
                    // Create red honeycomb for killer bee
                    for (int j = 0; j < maxHoneycombs; j++) {
                        if (!honeycomb_exists[j]) {
                        
                            honeycomb_x[j] = bee_x[i];
                            honeycomb_y[j] = bee_y[i];
                            honeycomb_exists[j] = true;
                            is_honeycomb_killer[j] = true; // Killer bee turned into red honeycomb
                            break;
                        }
                    }
                } else {
                    // Create yellow honeycomb for worker bee
                    for (int j = 0; j < maxHoneycombs; j++) {
                        if (!honeycomb_exists[j]) {
                            honeycomb_x[j] = bee_x[i];
                            honeycomb_y[j] = bee_y[i];
                            honeycomb_exists[j] = true;
                            is_honeycomb_killer[j] = false; // Worker bee turned into yellow honeycomb
                            break;
                        }
                    }
                }
                // Destroy the bullet after collision
                bullet_exists = false;
            }
        }
    }

    // Check collision between bees and existing honeycombs
for (int i = 0; i < numBees; i++) {
    if (bee_exists[i]) {
        for (int j = 0; j < maxHoneycombs; j++) {
            if (honeycomb_exists[j]) {
                 // Check for side collision with honeycomb
                if (bee_x[i] < honeycomb_x[j] + boxPixelsX && bee_x[i] + boxPixelsX > honeycomb_x[j] &&
                    bee_y[i] < honeycomb_y[j] + boxPixelsY && bee_y[i] + boxPixelsY > honeycomb_y[j]) 
                {
                    if (is_killer_bee[i]) {
                        // Killer bee just passes through without any effects
                        continue;
                    } else {
                        // Check if collision is from the side (not from top)
                        if (bee_y[i] + boxPixelsY > honeycomb_y[j] + boxPixelsY ||  // Bottom of bee is lower than top of honeycomb
                            bee_y[i] < honeycomb_y[j]) {  // Top of bee is above honeycomb
                            // Side collision: drop a tier and change direction
                            bee_y[i] += 32; // Drop a tier (move down)
                            bee_direction[i] = !bee_direction[i]; // Change direction
                        }
                        // If bee is on top of honeycomb, do nothing (prevent dropping)
                    }
                }
            }
        }
    }
   
}
// Check collision for each bee
for (int i = 0; i < numBees; i++) {
    if (bee_exists[i]) {
        bool isStuck = false;
        bool honeycombBelow = false;
        bool wallCollision = false;

        // Check for wall collision (close to left wall)
        if (bee_x[i] <= 50) {
            wallCollision = true;
        }

        // Check for honeycombs below and around the bee
        for (int j = 0; j < maxHoneycombs; j++) {
            if (honeycomb_exists[j]) {
                // Check for honeycomb directly below the bee (same x, close to y)
                if (bee_x[i] < honeycomb_x[j] + boxPixelsX && 
                    bee_x[i] + boxPixelsX > honeycomb_x[j] &&
                    bee_y[i] + boxPixelsY >= honeycomb_y[j] && 
                    bee_y[i] + boxPixelsY <= honeycomb_y[j] + boxPixelsY) {
                    honeycombBelow = true;
                }

                // Check for side collision with honeycomb (bee can't pass through it)
                if (bee_x[i] < honeycomb_x[j] + boxPixelsX && 
                    bee_x[i] + boxPixelsX > honeycomb_x[j] &&
                    bee_y[i] < honeycomb_y[j] + boxPixelsY && 
                    bee_y[i] + boxPixelsY > honeycomb_y[j]) {
                    // Bee is stuck if it's not a killer bee
                    if (!is_killer_bee[i]) {
                        isStuck = true;
                    }
                }
            }
        }

        // If bee is stuck between wall and honeycomb, create beehive
        if (isStuck && wallCollision && honeycombBelow && !is_killer_bee[i]) {
            // Convert bee to beehive
            bee_exists[i] = false;
            
              if (bee_y[i] <= 64) {
        score+=2000; // Top two tiers
    } else if (bee_y[i] <= 32*5 && bee_y[i] >= 64) {
        score += 1600;  // Third, fourth, and fifth tiers
    } else {
        score += 1000;  // Remaining tiers
    }
            // Find an empty slot for the new beehive
            for (int k = 0; k < maxBeehives; k++) {
                if (!beehiveExists[k]) {
                    // Create beehive at bee's position
                    beehiveX[k] = bee_x[i] + 20;  // Slight offset for visual placement
                    beehiveY[k] = bee_y[i] - 20;  // Slight offset above the ground
                    beehiveExists[k] = true;       // Mark this beehive as existing
                    break;
                }
            }
        }
        // Existing collision logic for non-stuck scenarios
        else {
            // If bee is not stuck, handle side collision causing bee to drop and change direction
            for (int j = 0; j < maxHoneycombs; j++) {
                if (honeycomb_exists[j]) {
                    // Check for side collision with honeycomb
                    if (bee_x[i] < honeycomb_x[j] + boxPixelsX && 
                        bee_x[i] + boxPixelsX > honeycomb_x[j] &&
                        bee_y[i] < honeycomb_y[j] + boxPixelsY && 
                        bee_y[i] + boxPixelsY > honeycomb_y[j]) 
                    { 
                        if (is_killer_bee[i]) {
                            // Killer bee just passes through without any effects
                            continue;
                        } else {
                            // Check if collision is from the side (not from top)
                            if (bee_y[i] + boxPixelsY > honeycomb_y[j] + boxPixelsY ||  
                                bee_y[i] < honeycomb_y[j]) {  
                                // Side collision: drop a tier and change direction
                                bee_y[i] += 32; // Drop a tier (move down)
                                bee_direction[i] = !bee_direction[i]; // Change direction
                            }
                        }
                    }
                }
            }
        }
    }
}
/////////

    
      // Static variable to track if it's the first bee reaching the ground
    static bool first_bee_ground = true;
   // Constant for spacing between flowers
    const int FLOWER_SPACING = 5;

    // Check bee ground collision and flower spawning
    for (int i = 0; i < numBees; i++) {
        if (bee_exists[i]) {
            // Check if bee has reached or passed the ground height
            if (bee_y[i] + boxPixelsY >= ground_height) {
                // Determine number of flowers to spawn
                int flowers_to_spawn = first_bee_ground ? 2 : 1;
                
                // Game screen width (adjust based on your actual screen width)
                int screen_width = 800; // Example width, replace with your actual screen width
                
                // Spawn flowers
                for (int f = 0; f < flowers_to_spawn; f++) {
                    // Find an empty flower slot
                    int current_slot = -1;
                    for (int j = 0; j < maxFlowers; j++) {
                        if (!flower_exists[j]) {
                            current_slot = j;
                            break;
                        }
                    }

                    // If we found a slot, create a flower
                    if (current_slot != -1) {
                        // Calculate flower x position
                        int flower_x_pos;
                        if (flowers_to_spawn == 2) {
                            // First bee: two flowers near the bee's x position
                            if (f == 0) {
                                // First flower slightly left of bee
                                flower_x_pos = bee_x[i] - boxPixelsX - FLOWER_SPACING;
                            }
                            else {
                                // Second flower slightly right of bee
                                flower_x_pos = bee_x[i] + boxPixelsX + FLOWER_SPACING;
                            }
                        }
                        else {
                            // Subsequent bees: random position on screen
                            int max_x = 960 - boxPixelsX;
                            flower_x_pos = rand() % (max_x - boxPixelsX) + boxPixelsX;
                        }

                        // Ensure no overlap with existing flowers
                        bool overlap = false;
                        for (int j = 0; j < maxFlowers; j++) {
                            if (flower_exists[j]) {
                                if (abs(flower_x[j] - flower_x_pos) < boxPixelsX + FLOWER_SPACING) {
                                    overlap = true;
                                    break;
                                }
                            }
                        }

                        // If no overlap, create the flower
                        if (!overlap) {
                            flower_x[current_slot] = flower_x_pos;
                            flower_y[current_slot] = ground_height - boxPixelsY;
                            flower_exists[current_slot] = true;
                            flower_creation_count++;
                        }
                    }
                }

                // Remove the bee
                bee_exists[i] = false;

                // Set first_bee_ground to false after first bee
                if (first_bee_ground) {
                    first_bee_ground = false;
                }

                // Penalty for letting bee reach ground
                score -= 50;
            }
        }
    }


   // Loop through each honeycomb
    for (int i = 0; i < maxHoneycombs; i++) {
        if (honeycomb_exists[i]) {
            // Check for collision between bullet and honeycomb
            if (bullet_exists && 
                bullet_x < honeycomb_x[i] + boxPixelsX && bullet_x + boxPixelsX > honeycomb_x[i] &&
                bullet_y < honeycomb_y[i] + boxPixelsY && bullet_y + boxPixelsY > honeycomb_y[i]) {
                
                // Mark the honeycomb as non-existing (it got hit)
                honeycomb_exists[i] = false;
                
                // Destroy the bullet after collision
                bullet_exists = false;
                
                // Optionally: Play a sound or trigger an animation when honeycomb is hit
                // Example: soundEffect.play();
            }
        }
    }
}
///////////////////////////////
// Function to create a beehive when the bee is stuck
void createBeehive(int bee_x[], int bee_y[], int beehiveX[], int beehiveY[], bool beehiveExists[], 
                   const int& numBees, const int& maxBeehives) {
     // Find an empty slot for the new beehive
    for (int k = 0; k < maxBeehives; k++) {
        if (!beehiveExists) {
            // Find the bee that's being converted to a beehive
            for (int i = 0; i < numBees; i++) {
                beehiveX[k] = bee_x[i] + 20;  // Slight offset for visual placement
                beehiveY[k]= bee_y[i] - 20;  // Slight offset above the ground
                beehiveExists[k] = true;      // Mark this beehive as existing
                break;  // Create only one beehive per call
            }
            break;
        }
    }
}

// Updated beehive drawing function
void drawBeehive(RenderWindow& window, int beehiveX[], int beehiveY[], bool beehiveExists[], 
                 Sprite& beehiveSprite, const int& maxBeehives)

{
    // Draw all existing beehives
    for (int i = 0; i < maxBeehives; i++) {
        if (beehiveExists[i]) {
            // Set the position of the beehive sprite and draw it
            beehiveSprite.setPosition(beehiveX[i], beehiveY[i]);
            window.draw(beehiveSprite);
        }
    }
}
//////////////////////////////
void moveBee(int& bee_x, int& bee_y, bool& bee_direction, bool& bee_exists, 
             bool& is_killer_bee, Sprite& beeSprite, 
             Texture& normalTexture, Texture& flippedTexture, 
             Texture& killerNormalTexture, Texture& killerFlippedTexture, 
             Clock& beeClock) {
    if (beeClock.getElapsedTime().asMilliseconds() < 50) return;
    beeClock.restart();

    // Speed depends on bee type
    float horizontalSpeed = is_killer_bee ? 20.0f : 15.0f;
    float verticalSpeed = 20.0f;

    // Bee's movement
    if (bee_direction) {
        bee_x += horizontalSpeed;
        if (bee_x > resolutionX - 46) {
            bee_direction = false;
            bee_y += verticalSpeed;
            beeSprite.setTexture(is_killer_bee ? killerNormalTexture : flippedTexture);
        }
    } else {
        bee_x -= horizontalSpeed;
        if (bee_x <= 0) {
            bee_direction = true;
            bee_y += verticalSpeed;
            beeSprite.setTexture(is_killer_bee ? killerFlippedTexture : normalTexture);
        }
    }
}

void drawBee(RenderWindow& window, int bee_x, int bee_y, Sprite& beeSprite) {
    beeSprite.setPosition(bee_x, bee_y);
    window.draw(beeSprite);
}

// Updated draw function for honeycombs
void drawHoneycombs(RenderWindow& window, 
                    int honeycomb_x[], int honeycomb_y[], bool honeycomb_exists[],
                    Sprite& honeycombSprite, Sprite& redhoneycombSprite, 
                    const int& maxHoneycombs, bool is_honeycomb_killer[]) 
{
    // Loop through all the honeycombs and draw them if they exist
    for (int i = 0; i < maxHoneycombs; i++) {
        if (honeycomb_exists[i]) {
            if (is_honeycomb_killer[i]) {
                // Draw red honeycomb for killer bees
                redhoneycombSprite.setPosition(honeycomb_x[i], honeycomb_y[i]);
                window.draw(redhoneycombSprite);
            } else {
                // Draw yellow honeycomb for worker bees
                honeycombSprite.setPosition(honeycomb_x[i], honeycomb_y[i]);
                window.draw(honeycombSprite);
            }
        }
    }
}




void drawFlowers(RenderWindow& window, 
                 int flower_x[], int flower_y[], bool flower_exists[],
                 Sprite& flowerSprite, const int& maxFlowers, const int& numBees) {
    for (int i = 0; i < maxFlowers; i++) {
        if (flower_exists[i]) {
            flowerSprite.setPosition(flower_x[i]-32, flower_y[i]-32);
            window.draw(flowerSprite);
        }
    }
}

void drawPlayer(RenderWindow& window, float& player_x, float& player_y, Sprite& playerSprite) {
    playerSprite.setPosition(player_x, player_y);
    window.draw(playerSprite);
}

void moveBullet(float& bullet_y, bool& bullet_exists, Clock& bulletClock) {
    if (bulletClock.getElapsedTime().asMilliseconds() < 20)
        return;
    bulletClock.restart();
    bullet_y -= 25;
    if (bullet_y < -32) {
        bullet_exists = false;
    }
}

void drawBullet(RenderWindow& window, float& bullet_x, float& bullet_y, Sprite& bulletSprite) {
    bulletSprite.setPosition(bullet_x, bullet_y);
    window.draw(bulletSprite);
}

void movePlayer(float& player_x, bool& moveLeft, bool& moveRight, float& keyTime) {
    float speed = boxPixelsX;
    if (moveLeft && player_x > 0) {
        player_x -= speed;
        keyTime = 0.0f;
    }
    if (moveRight && player_x < resolutionX - boxPixelsX) {
        player_x += speed;
        keyTime = 0.0f;
    }
}

void drawSprayCanStatus(RenderWindow& window, int remainingSprays[3]) {
    int canWidth = 30;
    int canHeight = 50;
    int gap = 5;
    int yellowGap = 1;

    for (int i = 0; i < 3; i++) {
        if (remainingSprays[i] <= 0) continue;
        RectangleShape canShape(Vector2f(canWidth, canHeight));
        canShape.setPosition(30 + i * (canWidth + gap), resolutionY - canHeight - 10);
        canShape.setFillColor(Color::Blue);
        window.draw(canShape);

        float sprayLevelHeight = (canHeight - (6 * yellowGap)) / 7.0f;
        for (int j = 0; j < 7; j++) {
            if (remainingSprays[i] > j * 8) {
                RectangleShape sprayBar(Vector2f(canWidth - 5, sprayLevelHeight));
                sprayBar.setPosition(canShape.getPosition().x + 2,
                                     canShape.getPosition().y + 1 + (yellowGap + sprayLevelHeight) * j);
                sprayBar.setFillColor(Color::Red);
                window.draw(sprayBar);
            }
        }
    }
}

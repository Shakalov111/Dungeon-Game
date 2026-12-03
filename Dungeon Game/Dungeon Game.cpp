#include "raylib.h"
#include <vector>
#include <string>
#include <cmath>
#include <random>
#include <cstdlib>
#include <ctime>

using namespace std;
const int TILE_SIZE = 32;

enum class TileType
{
    Wall,
    Floor,
    Door,
    Chest
};
struct Room {
    int x;
    int y;
    int width = 5 + (rand() % 6);
    int height = 5 + (rand() % 5);

    bool Intersects(const Room& other) const {
        int centrX = x + width / 2;
        int centrY = y + height / 2;
        int othercentrX = other.x + other.width / 2;
        int othercentrY = other.y + other.height / 2;
        int dx = centrX - othercentrX;
        int dy = centrY - othercentrY;

        int distance = sqrt(dx * dx + dy * dy);
        if (distance < 7) return true;
        return false;
    }

    int getCentrX() const {
        return x + width / 2;
    }

    int getCentrY() const {
        return y + height / 2;
    }


};
class Dungeon {
private:
    int width;
    int height;
    vector<Room> roomsList;
    vector<vector<TileType>> map;

    void carveCorridorBrush(int cx, int cy) {
        for (int dy = 0; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                int nx = cx + dx;
                int ny = cy + dy;

                if (nx >= 1 && nx < width - 1 && ny >= 1 && ny < height - 1) {
                    map[ny][nx] = TileType::Floor;
                }
            }
        }
    }

public:
    Dungeon(int w, int h) {
        width = w;
        height = h;
        map.resize(height, vector<TileType>(width, TileType::Wall));

    }

    const vector<Room>& getRooms() const {
        return roomsList;
    }

    void Draw(const Camera2D& camera) const {
        int visibleWidth = GetScreenWidth() / camera.zoom;
        int visibleHeight = GetScreenHeight() / camera.zoom;
        int tilesX = (int)((visibleWidth / 2.0f) / TILE_SIZE) + 2;
        int tilesY = (int)((visibleHeight / 2.0f) / TILE_SIZE) + 2;
        int centerX = (int)(camera.target.x / TILE_SIZE);
        int centerY = (int)(camera.target.y / TILE_SIZE);
        int startX = max(0, centerX - tilesX);
        int endX = min(width, centerX + tilesX);
        int startY = max(0, centerY - tilesY);
        int endY = min(height, centerY + tilesY);
        for (int y = startY; y < endY; y++)
        {
            for (int x = startX; x < endX; x++)
            {
                Rectangle tile = {
                    (float)(x * TILE_SIZE),
                    (float)(y * TILE_SIZE),
                    (float)TILE_SIZE,
                    (float)TILE_SIZE
                };

                if (map[y][x] == TileType::Wall)
                {
                    DrawRectangleRec(tile, DARKGRAY);
                    DrawRectangleLinesEx(tile, 1, GRAY);
                }
                else
                {
                    DrawRectangleRec(tile, Color{ 65, 60, 55, 255 });
                    DrawRectangleLinesEx(
                        tile, 1, Color{ 75, 70, 65, 255 }
                    );
                }
            }
        }
    }
    void miniMap(Vector2 playerpos, const vector<Vector2>& enemyPositions) const {
        int mapSize = 2;
        int mapW = width * mapSize;
        int mapH = height * mapSize;
        int startX = GetScreenWidth() - mapW - 20;
        int startY = 20;
        DrawRectangle(startX - 2, startY - 2, mapW + 4, mapH + 4, Fade(BLACK, 0.75f));
        DrawRectangleLines(startX - 2, startY - 2, mapW + 4, mapH + 4, GOLD);

        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                if (map[y][x] != TileType::Wall)
                {
                    DrawRectangle(
                        startX + x * mapSize,
                        startY + y * mapSize,
                        mapSize,
                        mapSize,
                        GRAY
                    );
                }
            }
        }

        for (const auto& pos : enemyPositions)
        {
            int ex = (int)(pos.x / TILE_SIZE);
            int ey = (int)(pos.y / TILE_SIZE);
            DrawRectangle(startX + ex * mapSize, startY + ey * mapSize, mapSize + 1, mapSize + 1, RED);
        }

        int px = (int)(playerpos.x / TILE_SIZE);
        int py = (int)(playerpos.y / TILE_SIZE);
        DrawRectangle(startX + px * mapSize - 1, startY + py * mapSize - 1, mapSize + 2, mapSize + 2, GOLD);
    }
    
    bool CheckWallCollision(Rectangle player) const
    {

        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                if (map[y][x] == TileType::Wall)
                {
                    Rectangle wall = {
                        (float)(x * TILE_SIZE),
                        (float)(y * TILE_SIZE),
                        (float)TILE_SIZE,
                        (float)TILE_SIZE
                    };

                    if (CheckCollisionRecs(player, wall))
                        return true;
                }
            }
        }

        return false;
    }

    void generateMap(Room room) {
        for (int y = room.y; y < room.y + room.height; y++)
        {
            for (int x = room.x; x < room.x + room.width; x++)
            {
                if (x >= 0 && x < width && y >= 0 && y < height) {
                    map[y][x] = TileType::Floor;
                }
            }
        }
    }

    void generateDungion(int maxRooms) {
        roomsList.clear();
        for (;maxRooms > 0;maxRooms--) {
            Room room;
            room.x = 1 + (rand() % (width - room.width - 2));
            room.y = 1 + (rand() % (height - room.height - 2));
            bool overlaps = false;
            for (auto i : roomsList) {
                if (room.Intersects(i)) {
                    overlaps = true;
                    break;
                }
            }
            if (!overlaps) {
                generateMap(room);

                if (!roomsList.empty()) {
                    Room prev = roomsList.back();
                    int prevCenterX = prev.x + prev.width / 2;
                    int prevCenterY = prev.y + prev.height / 2;

                    int currCenterX = room.x + room.width / 2;
                    int currCenterY = room.y + room.height / 2;

                    createCorridor(prevCenterX, prevCenterY, currCenterX, currCenterY);
                }

                roomsList.push_back(room);
            }

        }
        if (roomsList.size() > 2) {
            int extraCorridors = roomsList.size() / 3;

            for (int i = 0; i < extraCorridors; i++) {
                int indexA = rand() % roomsList.size();
                int indexB = rand() % roomsList.size();


                if (indexA != indexB) {
                    createCorridor(
                        roomsList[indexA].getCentrX(), roomsList[indexA].getCentrY(),
                        roomsList[indexB].getCentrX(), roomsList[indexB].getCentrY()
                    );
                }
            }
        }

    }
    Room getspawnRoom() const {
        return roomsList[0];
    }

    void createCorridor(int x1, int y1, int x2, int y2) {
        if (rand() % 2 == 0) {
            while (x1 != x2) {
                carveCorridorBrush(x1, y1);
                x1 += (x1 < x2) ? 1 : -1;
            }
            while (y1 != y2) {
                carveCorridorBrush(x1, y1);
                y1 += (y1 < y2) ? 1 : -1;
            }
        }
        else {
            while (y1 != y2) {
                carveCorridorBrush(x1, y1);
                y1 += (y1 < y2) ? 1 : -1;
            }
            while (x1 != x2) {
                carveCorridorBrush(x1, y1);
                x1 += (x1 < x2) ? 1 : -1;
            }
        }
        carveCorridorBrush(x1, y1);
    }
};

class Enemy
{
private:
    Vector2 position;
    float speed;
    float size;
    int hp;
    float detectionRadius;

public:
    Enemy(float startX, float startY)
    {
        position = { startX, startY };
        speed = 90.0f + (float)(rand() % 41);
        size = 22.0f;
        hp = 3;
        detectionRadius = 260.0f;
    }

    Rectangle GetBounds() const
    {
        return {
            position.x - size / 2,
            position.y - size / 2,
            size,
            size
        };
    }

    void Update(float deltaTime, Vector2 playerPos, const Dungeon& dungeon)
    {
        if (!IsAlive()) return;

        float dx = playerPos.x - position.x;
        float dy = playerPos.y - position.y;
        float distance = sqrtf(dx * dx + dy * dy);


        if (distance > detectionRadius || distance < 1.0f) return;


        dx /= distance;
        dy /= distance;

        float moveX = dx * speed * deltaTime;
        float moveY = dy * speed * deltaTime;


        position.x += moveX;
        if (dungeon.CheckWallCollision(GetBounds())) {
            position.x -= moveX;
        }


        position.y += moveY;
        if (dungeon.CheckWallCollision(GetBounds())) {
            position.y -= moveY;
        }
    }

    void Draw() const
    {
        if (!IsAlive()) return;

        Rectangle bounds = GetBounds();
        DrawRectangleRec(bounds, RED);
        DrawRectangleLinesEx(bounds, 2, MAROON);
    }

    void TakeDamage(int damage)
    {
        hp -= damage;
    }

    bool IsAlive() const
    {
        return hp > 0;
    }

    Vector2 GetPosition() const
    {
        return position;
    }
};

class Player
{
private:
    Vector2 position;
    float speed;
    float size;
    Vector2 attackDir = { 1, 0 };   
    float attackTimer = 0.0f;       
    float attackCooldown = 0.0f;    
    bool hitApplied = false;        

public:
    Player(int spawnx, int spawny)
    {
        position = { (float) spawnx, (float) spawny };
        speed = 180.0f;
        size = 22.0f;
    }

    Vector2 GetPosition() const
    {
        return position;
    }
    Rectangle GetBounds() const
    {
        return {
            position.x - size / 2,
            position.y - size / 2,
            size,
            size
        };
    }
    Rectangle GetAttackHitbox() const
    {
        float reach = 28.0f;      
        float attackSize = 32.0f; 

        float centerX = position.x + attackDir.x * reach;
        float centerY = position.y + attackDir.y * reach;

        return {
            centerX - attackSize / 2,
            centerY - attackSize / 2,
            attackSize,
            attackSize
        };
    }

    void Update(float deltaTime, Dungeon& dungeon, const Camera2D& camera, vector<Enemy>& enemies)
    {
        Vector2 direction = { 0, 0 };

        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
            direction.y -= 1;

        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
            direction.y += 1;

        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
            direction.x -= 1;

        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
            direction.x += 1;

        float length = sqrtf(
            direction.x * direction.x +
            direction.y * direction.y
        );

        if (length > 0)
        {
            direction.x /= length;
            direction.y /= length;
        }

        float moveX = direction.x * speed * deltaTime;
        float moveY = direction.y * speed * deltaTime;

        
        position.x += moveX;

        if (dungeon.CheckWallCollision(GetBounds())) {
            position.x -= moveX;
        }
        
        position.y += moveY;

        if (dungeon.CheckWallCollision(GetBounds())){
            position.y -= moveY;
        }
        if (attackTimer > 0) attackTimer -= deltaTime;
        if (attackCooldown > 0) attackCooldown -= deltaTime;

        
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && attackCooldown <= 0)
        {
            
            Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(), camera);

            float dx = mouseWorld.x - position.x;
            float dy = mouseWorld.y - position.y;
            float dist = sqrtf(dx * dx + dy * dy);

            if (dist > 0.01f) {
                attackDir = { dx / dist, dy / dist };
            }

            attackTimer = 0.15f;     
            attackCooldown = 0.35f;  
            hitApplied = false;
        }

        
        if (attackTimer > 0 && !hitApplied)
        {
            Rectangle hitbox = GetAttackHitbox();
            for (auto& enemy : enemies)
            {
                if (enemy.IsAlive() && CheckCollisionRecs(hitbox, enemy.GetBounds()))
                {
                    enemy.TakeDamage(1);
                }
            }
            hitApplied = true;
        }
            
    }

    

    void Draw(const Camera2D& camera) const
    {
        Rectangle bounds = GetBounds();
        DrawRectangleRec(bounds, GOLD);

        
        Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(), camera);
        float dx = mouseWorld.x - position.x;
        float dy = mouseWorld.y - position.y;
        float dist = sqrtf(dx * dx + dy * dy);
        if (dist > 0.01f) {
            dx /= dist;
            dy /= dist;
        }

        DrawCircle(
            (int)(position.x + dx * 6.0f),
            (int)(position.y + dy * 6.0f),
            4,
            DARKBROWN
        );

        
        if (attackTimer > 0)
        {
            Rectangle hitbox = GetAttackHitbox();
            DrawRectangleRec(hitbox, Fade(WHITE, 0.5f));
            DrawRectangleLinesEx(hitbox, 2, YELLOW);
        }
    }
};


int main()
{
    srand(time(0));
    InitWindow(1000, 650, "Dungeon Game");

    SetTargetFPS(60);

    

    Camera2D camera = { 0 };

    camera.offset = {
        500,
        325
    };

    camera.rotation = 0;
    camera.zoom = 1.5f;
    Dungeon dungeon = Dungeon(100, 100);
    dungeon.generateDungion(35);
    Room room = dungeon.getspawnRoom();
    vector<Enemy> enemies;
    
   
    
    int spawnx = (room.x + room.width / 2) * TILE_SIZE;
    int spawny = (room.y + room.height / 2) * TILE_SIZE;
    Player player(spawnx, spawny);

    
    const vector<Room>& rooms = dungeon.getRooms();
    for (size_t i = 1; i < rooms.size(); i++) {
        float enemyX = (float)(rooms[i].getCentrX() * TILE_SIZE);
        float enemyY = (float)(rooms[i].getCentrY() * TILE_SIZE);
        enemies.push_back(Enemy(enemyX, enemyY));
    }

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        
        player.Update(deltaTime, dungeon, camera, enemies);
        for (auto& enemy : enemies) {
            enemy.Update(deltaTime, player.GetPosition(), dungeon);
        }
        camera.target = player.GetPosition();

        BeginDrawing();

        ClearBackground(BLACK);

        BeginMode2D(camera);

        dungeon.Draw(camera);
        for (const auto& enemy : enemies) {
            enemy.Draw();
        }
        player.Draw(camera);

        EndMode2D();

        vector<Vector2> enemyPositions;
        for (const auto& enemy : enemies) {
            if (enemy.IsAlive()) {
                enemyPositions.push_back(enemy.GetPosition());
            }
        }

        dungeon.miniMap(player.GetPosition(), enemyPositions);
        DrawText("DUNGEON GAME", 20, 20, 25, GOLD);
        DrawText("WASD / Arrows - Move", 20, 55, 18, WHITE);
        DrawText("LMB - Attack", 20, 80, 18, WHITE);
        DrawText("ESC - Exit", 20, 105, 18, LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}

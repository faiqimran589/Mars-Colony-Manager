// mars_sfml3d.cpp - 3D CITY version of Mars Colony Manager (manual mode)
// - A whole Mars city: big realistic buildings, habitats, domes, towers, roads, rovers, mountains
// - You can ENTER every building (F at the door). Inside, the workers of that job work at stations
// - Third-person camera follows the Commander, events happen in the city
// Reuses ALL game logic from the team's main.cpp. main.cpp is NOT changed.
//
// Build (Windows / MinGW):
//   g++ mars_sfml3d.cpp -o mars3d.exe -I C:/SFML-2.6.1/include -L C:/SFML-2.6.1/lib -lsfml-graphics -lsfml-window -lsfml-system -lopengl32
//
// Controls:
//   WASD / arrows   = move the Commander (relative to the camera)
//   F               = enter a building (stand at its door) / leave (stand on the green circle)
//   E / Q           = +1 / -1 worker for the building you are at / inside
//   Space / Enter   = run the sol
//   Right-mouse drag = rotate camera, mouse wheel = zoom

// SFML / OpenGL headers MUST come before main.cpp (main.cpp has "using namespace std",
// which clashes with the Windows 'byte' type if windows.h is included after it).
#include <SFML/Graphics.hpp>
#include <SFML/OpenGL.hpp>
#include <cmath>

#define main console_main      // the console main() gets another name
#include "main.cpp"            // all constants, arrays and logic functions
#undef main

const int WIN_W = 1000, WIN_H = 700;
const float PI_F = 3.14159265f;

const int MENU = 0, GAME = 1, REPORT = 2, HELP = 3;   // screens
int screen = MENU;
int finalResult = 0;                                  // 1 = survived, 2 = lost
string eventLine = "";
sf::Font font;

// ---------- world state ----------
const float EVENT_TIME = 3.2f;                        // how long an event animation plays
struct Sprite { float x, z; };
Sprite sp[TOTAL_WORKERS];                             // 20 worker sprites (outside walking)
float cmdX = 0, cmdZ = 12, cmdHeading = 180;          // Commander in the city
bool cmdMoving = false;
int insideB = 0;                                      // 0 = in the city, else the building we are in
float intX = 0, intZ = 10.5f, intHeading = 180;       // Commander inside a building
bool intMoving = false;
float gt = 0;                                         // animation time
bool running = false;                                 // sol animation playing
float runTime = 0;
float eventAnim = 0;                                  // seconds left of event animation
int evType = 0;                                       // which event is animating
int pendingEnd = 0;                                   // game ended, show report after animation

// camera
float camYaw = 0.0f, camPitch = 0.5f, camDist = 26.0f;
float camTX = 0, camTZ = 12;                          // camera follow point (city)
float savedYaw = 0, savedPitch = 0.5f, savedDist = 26;
bool dragging = false;
int lastMX = 0, lastMY = 0;
float mvm[16], prm[16];                               // saved matrices (3D -> 2D labels)
float lastCamEX = 0, lastCamEY = 20, lastCamEZ = 40;  // latest camera eye position in world space
float lastCamTX = 0, lastCamTY = 1.5f, lastCamTZ = 0; // latest camera look target in world space

// fade between city and interior
float fade = 0;
int fadeState = 0;                                    // 0 none, 1 fading out, 2 fading in
int fadeTarget = -1;                                  // building to enter, -1 = leave

// city layout
struct V2 { float x, z; };
V2 bPos[6];
float bRot[6];                                        // yaw of each building (door faces the plaza)
const float DOOR_OFF = 9.0f;                          // door point distance from building centre

bool busy() { return running || eventAnim > 0; }
bool stormNow() { return evType == 1 && eventAnim > 0; }
float stormFade() {
    if (!stormNow()) return 0;
    float p = EVENT_TIME - eventAnim;
    return fmin(1.0f, fmin(p, eventAnim) / 0.5f);
}

sf::Color C(int r, int g, int b) { return sf::Color((sf::Uint8)r, (sf::Uint8)g, (sf::Uint8)b); }
sf::Color ca(sf::Color c, float a) {
    if (a < 0) a = 0;
    if (a > 255) a = 255;
    c.a = (sf::Uint8)a;
    return c;
}
sf::Color jobColor(int j) {
    if (j == OXYGEN) return C(90, 180, 230);
    if (j == WATER)  return C(60, 110, 230);
    if (j == POWER)  return C(240, 210, 60);
    if (j == FOOD)   return C(80, 190, 90);
    if (j == REPAIR) return C(230, 120, 40);
    return C(120, 120, 120);
}
string buildingName(int j) {
    if (j == OXYGEN) return "Oxygen Plant";
    if (j == WATER)  return "Water Plant";
    if (j == POWER)  return "Power Station";
    if (j == FOOD)   return "Greenhouse";
    return "Repair Workshop";
}
float hsh(int n) { float s = sin(n * 12.9898f) * 43758.5453f; return s - floor(s); }

// ---------- cinematic 3D paraglider state ----------
sf::Texture pilotFaceTex;
sf::Texture pilotStandTex;
sf::Texture pilotWalkTex;
bool hasPilotFace = false;
bool hasPilotStand = false;
bool hasPilotWalk = false;
bool pilotFacingRight = true;
float pilotWalkTime = 0.0f;
struct FootDust { float x, y, z, life, maxLife; };
const int MAX_DUST = 24;
FootDust footDust[MAX_DUST];
int footDustHead = 0;
float footDustTimer = 0.0f;
int activeChar = 0;                                   // 0 = Commander, 1 = Pilot (you)
float pilotX = 0.0f, pilotZ = 0.0f, pilotHeading = 0.0f;
bool pilotMoving = false;
float pilotDirX = 0.0f, pilotDirZ = 1.0f;             // forward facing vector (+Z default)

// ---------- 2 companion squad members (total 3 paratroopers with you!) ----------
const int NUM_SQUAD = 2;
struct SquadMember {
    float x, y, z;
    float yaw, pitch, roll, scale;
    float heading;
    float walkTime;
    bool moving;
    bool facingRight;
    float airOffX, airOffY, airOffZ;      // airborne V-formation offset from leader
    float followBack, followSide;         // ground formation offset behind pilot
    sf::Color suitColor;
    sf::Color accentColor;
    sf::Color wingPrimary;
    sf::Color wingSecondary;
    sf::Texture bodyTex, standTex, walkTex;
    bool hasBody, hasStand, hasWalk;
    const char* label;
};
SquadMember squad[NUM_SQUAD];

struct PgTrail3D {
    float x, y, z;
    float life, maxLife;
};
const int PG3D_MAX_TRAIL = 48;
PgTrail3D pg3dTrail[PG3D_MAX_TRAIL];
int pg3dTrailHead = 0;
float pg3dTrailTimer = 0.0f;

float pg3dTime = 0.0f;
float pg3dX = 0.0f, pg3dY = 8.5f, pg3dZ = 0.0f;
float pg3dYaw = 0.0f;     // degrees around Y (+Z forward)
float pg3dPitch = 0.0f;   // degrees around X
float pg3dRoll = 0.0f;    // degrees around Z (banking)
float pg3dScale = 1.55f;  // visual world scale
int   pg3dPhase = 0;      // 0 = heli zoomed-in cockpit, 1 = descend & land on H, 2 = landed/playable
float heliX = 0.0f, heliY = 12.5f, heliZ = 14.0f;
float heliYaw = 0.0f, heliPitch = 0.0f, heliRoll = 0.0f;
float heliRotorAngle = 0.0f, heliRotorSpeed = 950.0f;
bool  heliVisible = true, heliDone = false;
float heliCamBlend = 0.0f;   // 1.0 = zoomed into helicopter cockpit, 0.0 = normal game camera
float heliCamEX = 0.0f, heliCamEY = 13.0f, heliCamEZ = 22.0f;
float heliCamTX = 0.0f, heliCamTY = 12.5f, heliCamTZ = 14.0f;

float pg3dClamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }
float pg3dSmooth(float t) { t = pg3dClamp01(t); return t * t * (3.0f - 2.0f * t); }
float pg3dEaseOutCubic(float t) { t = pg3dClamp01(t); float u = 1.0f - t; return 1.0f - u * u * u; }
float pg3dLerp(float a, float b, float t) { return a + (b - a) * t; }
float pg3dLerpAngle(float a, float b, float t) {
    float diff = fmod(b - a + 540.0f, 360.0f) - 180.0f;
    return a + diff * t;
}

bool isFullBodyTex = false;

void loadPilotFace3D() {
    const char* bodyCandidates[1] = {
        "assets/pilot_body.png"
    };
    for (int i = 0; i < 1; i++) {
        if (pilotFaceTex.loadFromFile(bodyCandidates[i])) {
            pilotFaceTex.setSmooth(true);
            hasPilotFace = true;
            isFullBodyTex = true;
            cout << "Loaded FULL-BODY pilot texture: " << bodyCandidates[i] << endl;
            return;
        }
    }
    const char* faceCandidates[2] = {
        "assets/pilot_face.png",
        "assets/faiq-pic3-compressed.jpg"
    };
    for (int i = 0; i < 2; i++) {
        if (pilotFaceTex.loadFromFile(faceCandidates[i])) {
            pilotFaceTex.setSmooth(true);
            hasPilotFace = true;
            isFullBodyTex = false;
            cout << "Loaded pilot face fallback: " << faceCandidates[i] << endl;
            return;
        }
    }
    cerr << "WARNING: pilot_body.png not found! Place it inside the assets/ folder." << endl;
}

void loadPilotStand3D() {
    const char* standCandidates[1] = {
        "assets/pilot_standing.png"
    };
    for (int i = 0; i < 1; i++) {
        if (pilotStandTex.loadFromFile(standCandidates[i])) {
            pilotStandTex.setSmooth(true);
            hasPilotStand = true;
            cout << "Loaded STANDING pilot texture: " << standCandidates[i] << endl;
            return;
        }
    }
    cerr << "Note: assets/pilot_standing.png not found, will reuse pilot_body.png after landing." << endl;
}

void loadPilotWalk3D() {
    const char* walkCandidates[1] = {
        "assets/pilot_walk1.png"
    };
    for (int i = 0; i < 1; i++) {
        if (pilotWalkTex.loadFromFile(walkCandidates[i])) {
            pilotWalkTex.setSmooth(true);
            hasPilotWalk = true;
            cout << "Loaded WALKING pilot texture: " << walkCandidates[i] << endl;
            return;
        }
    }
    cerr << "Note: assets/pilot_walk1.png not found, will use standing sprite while walking." << endl;
}

void initSquad() {
    // Tight V-formation offsets behind the leader (total 3 paratroopers: You + Friend 1 + Friend 2)
    const float airOff[NUM_SQUAD][3] = {
        { -6.4f,  0.85f, -4.4f },
        {  6.4f,  0.85f, -4.4f }
    };
    const float groundOff[NUM_SQUAD][2] = {
        { 4.6f, -4.4f },   // back-left
        { 4.6f,  4.4f }    // back-right
    };
    const sf::Color suits[NUM_SQUAD] = {
        sf::Color(235, 240, 248),
        sf::Color(228, 236, 245)
    };
    const sf::Color accents[NUM_SQUAD] = {
        sf::Color(46, 196, 182),    // Teal
        sf::Color(74, 144, 226)     // Royal Blue
    };
    const sf::Color wing1[NUM_SQUAD] = {
        sf::Color(46, 196, 182),
        sf::Color(74, 144, 226)
    };
    const sf::Color wing2[NUM_SQUAD] = {
        sf::Color(230, 248, 245),
        sf::Color(232, 240, 252)
    };
    const char* labels[NUM_SQUAD] = { "Friend 1", "Friend 2" };

    for (int i = 0; i < NUM_SQUAD; i++) {
        squad[i].x = groundOff[i][1];
        squad[i].y = 8.5f + airOff[i][1];
        squad[i].z = -groundOff[i][0];
        squad[i].yaw = 0.0f;
        squad[i].pitch = 0.0f;
        squad[i].roll = 0.0f;
        squad[i].scale = 1.0f;
        squad[i].heading = 0.0f;
        squad[i].walkTime = i * 0.8f;
        squad[i].moving = false;
        squad[i].facingRight = true;
        squad[i].airOffX = airOff[i][0];
        squad[i].airOffY = airOff[i][1];
        squad[i].airOffZ = airOff[i][2];
        squad[i].followBack = groundOff[i][0];
        squad[i].followSide = groundOff[i][1];
        squad[i].suitColor = suits[i];
        squad[i].accentColor = accents[i];
        squad[i].wingPrimary = wing1[i];
        squad[i].wingSecondary = wing2[i];
        squad[i].label = labels[i];
    }
}

void loadSquadTextures() {
    initSquad();
    for (int i = 0; i < NUM_SQUAD; i++) {
        int n = i + 1;
        char p[64];
        squad[i].hasBody = squad[i].hasStand = squad[i].hasWalk = false;

        sprintf(p, "assets/friend%d_body.png", n);
        if (squad[i].bodyTex.loadFromFile(p)) {
            squad[i].bodyTex.setSmooth(true);
            squad[i].hasBody = true;
            cout << "Loaded friend " << n << " airborne body texture!" << endl;
        }
        sprintf(p, "assets/friend%d_standing.png", n);
        if (squad[i].standTex.loadFromFile(p)) {
            squad[i].standTex.setSmooth(true);
            squad[i].hasStand = true;
            cout << "Loaded friend " << n << " standing texture!" << endl;
        }
        sprintf(p, "assets/friend%d_walk1.png", n);
        if (squad[i].walkTex.loadFromFile(p)) {
            squad[i].walkTex.setSmooth(true);
            squad[i].hasWalk = true;
            cout << "Loaded friend " << n << " walking texture!" << endl;
        }
    }
}

void collide(float& x, float& z);

void updateParaglider3D(float dt) {
    pg3dTime += dt;
    heliCamBlend = 0.0f;
    heliVisible = false;
    heliDone = true;

    // 3-paratrooper flight timeline:
    //   0.0 - 3.2s : Phase 0 - Approach toward the camera facing viewer in V-formation
    //   3.2 - 6.5s : Phase 1 - Smoothly descend and land on the H helipad (0, 0)
    //   6.5s+      : Phase 2 - Parachutes disappear! You stand bigger & both friends follow behind
    const float T_APPROACH = 3.2f;
    const float T_LAND     = 3.3f;
    const float LAND_SCALE = 1.32f;
    const float LAND_Y     = 1.35f * LAND_SCALE;

    for (int i = 0; i < PG3D_MAX_TRAIL; i++) {
        if (pg3dTrail[i].life > 0.0f) pg3dTrail[i].life -= dt;
    }

    if (pg3dTime < T_APPROACH) {
        pg3dPhase = 0;
        float t = pg3dTime / T_APPROACH;
        float e = pg3dEaseOutCubic(t);

        float fx = lastCamEX - lastCamTX;
        float fz = lastCamEZ - lastCamTZ;
        float fl = sqrt(fx * fx + fz * fz);
        if (fl < 0.001f) { fx = 0.0f; fz = 1.0f; }
        else { fx /= fl; fz /= fl; }
        float rx = -fz, rz = fx;

        float startDist = (screen == MENU) ? 44.0f : 22.0f;
        float endDist   = (screen == MENU) ? 18.0f : 12.0f;
        float distFromEye = pg3dLerp(startDist, endDist, e);

        float startY = (screen == MENU) ? 12.5f : 9.4f;
        float endY   = (screen == MENU) ? 9.2f  : 6.8f;
        float sway   = sin(t * PI_F * 1.4f) * 1.6f * (1.0f - t * 0.5f);

        pg3dX = lastCamEX - fx * distFromEye + rx * sway;
        pg3dZ = lastCamEZ - fz * distFromEye + rz * sway;
        pg3dY = pg3dLerp(startY, endY, e) + sin(pg3dTime * 2.4f) * 0.22f;

        float toCamX = lastCamEX - pg3dX;
        float toCamZ = lastCamEZ - pg3dZ;
        pg3dYaw = atan2(toCamX, toCamZ) * 180.0f / PI_F + sin(pg3dTime * 1.8f) * 3.5f;
        pg3dPitch = pg3dLerp(-4.0f, 1.0f, e);
        pg3dRoll = sin(pg3dTime * 1.9f) * 6.0f;
        pg3dScale = pg3dLerp(1.05f, 1.45f, e);
    } else if (pg3dTime < T_APPROACH + T_LAND) {
        pg3dPhase = 1;
        float t = (pg3dTime - T_APPROACH) / T_LAND;
        float s = pg3dSmooth(t);

        float blend = pg3dClamp01(dt * (1.6f + 3.2f * s));
        pg3dX = pg3dLerp(pg3dX, 0.0f, blend);
        pg3dZ = pg3dLerp(pg3dZ, 0.0f, blend);
        pg3dY = pg3dLerp(pg3dY, LAND_Y, blend);

        pg3dYaw   = pg3dLerpAngle(pg3dYaw, 0.0f, pg3dClamp01(dt * (2.5f + 3.5f * s)));
        pg3dRoll  = pg3dLerp(pg3dRoll, 0.0f, pg3dClamp01(dt * 4.5f));
        pg3dPitch = pg3dLerp(pg3dPitch, 0.0f, pg3dClamp01(dt * 4.5f));
        pg3dScale = pg3dLerp(pg3dScale, LAND_SCALE, pg3dClamp01(dt * 3.0f));
    } else {
        if (pg3dPhase != 2) {
            pilotX = 0.0f;
            pilotZ = 0.0f;
            pilotHeading = 0.0f;
            pilotDirX = 0.0f;
            pilotDirZ = 1.0f;
        }
        pg3dPhase = 2;
        pg3dX = pilotX;
        pg3dZ = pilotZ;
        pg3dY = 0.0f;
        pg3dYaw = pilotHeading;
        pg3dRoll = 0.0f;
        pg3dPitch = 0.0f;
        pg3dScale = LAND_SCALE;
    }

    // Update the 2 companion squad members (total 3 paratroopers with you!)
    for (int i = 0; i < NUM_SQUAD; i++) {
        SquadMember& m = squad[i];
        float stagger = (float)i * 0.75f;
        if (pg3dPhase == 0) {
            float swayX = sin(pg3dTime * 1.9f + stagger) * 0.65f;
            float swayY = sin(pg3dTime * 2.5f + stagger) * 0.25f;
            m.x = pg3dX + m.airOffX + swayX;
            m.z = pg3dZ + m.airOffZ;
            m.y = pg3dY + m.airOffY + swayY;
            m.yaw = pg3dYaw + sin(pg3dTime * 1.7f + stagger) * 4.5f;
            m.pitch = pg3dPitch;
            m.roll = sin(pg3dTime * 2.0f + stagger) * 7.5f;
            m.scale = pg3dScale * 0.90f;
            m.moving = false;
        } else if (pg3dPhase == 1) {
            float t = (pg3dTime - T_APPROACH) / T_LAND;
            float s = pg3dSmooth(t);
            float blend = pg3dClamp01(dt * (1.5f + 3.0f * s));
            float landX = m.followSide;
            float landZ = -m.followBack;
            m.x = pg3dLerp(m.x, landX, blend);
            m.z = pg3dLerp(m.z, landZ, blend);
            m.y = pg3dLerp(m.y, 1.25f, blend);
            m.yaw = pg3dLerpAngle(m.yaw, 0.0f, pg3dClamp01(dt * (2.5f + 3.2f * s)));
            m.roll = pg3dLerp(m.roll, 0.0f, pg3dClamp01(dt * 4.5f));
            m.pitch = pg3dLerp(m.pitch, 0.0f, pg3dClamp01(dt * 4.5f));
            m.scale = pg3dLerp(m.scale, 1.18f, pg3dClamp01(dt * 3.0f));
            m.moving = false;
        } else {
            m.y = 0.0f;
            float sideX = -pilotDirZ, sideZ = pilotDirX;
            float tx = pilotX - pilotDirX * m.followBack + sideX * m.followSide;
            float tz = pilotZ - pilotDirZ * m.followBack + sideZ * m.followSide;
            float dx = tx - m.x;
            float dz = tz - m.z;
            float dist = sqrt(dx * dx + dz * dz);
            if (dist > 0.35f) {
                float spd = (dist > 8.0f) ? 10.2f : 8.6f;
                float step = fmin(dist, spd * dt);
                m.x += (dx / dist) * step;
                m.z += (dz / dist) * step;
                m.heading = atan2(dx, dz) * 180.0f / PI_F;
                m.moving = true;
                m.walkTime += dt;
                float camFX = lastCamEX - lastCamTX;
                float camFZ = lastCamEZ - lastCamTZ;
                float camFL = sqrt(camFX * camFX + camFZ * camFZ);
                if (camFL > 0.001f) {
                    camFX /= camFL; camFZ /= camFL;
                    float camRX = -camFZ, camRZ = camFX;
                    float sr = (dx / dist) * camRX + (dz / dist) * camRZ;
                    if (fabs(sr) > 0.08f) m.facingRight = (sr > 0.0f);
                }
            } else {
                m.moving = false;
                m.heading = pg3dLerpAngle(m.heading, pilotHeading, pg3dClamp01(dt * 4.0f));
            }
            collide(m.x, m.z);
            if (m.x < -75) m.x = -75;
            if (m.x > 75) m.x = 75;
            if (m.z < -58) m.z = -58;
            if (m.z > 75) m.z = 75;
        }
    }

    // Spawn soft wingtip trails while airborne
    if (pg3dPhase < 2) {
        pg3dTrailTimer += dt;
        if (pg3dTrailTimer >= 0.055f) {
            pg3dTrailTimer = 0.0f;
            float yr = pg3dYaw * PI_F / 180.0f;
            float wx = cos(yr) * 3.85f * pg3dScale;
            float wz = -sin(yr) * 3.85f * pg3dScale;
            for (int side = -1; side <= 1; side += 2) {
                pg3dTrail[pg3dTrailHead].x = pg3dX + wx * side;
                pg3dTrail[pg3dTrailHead].y = pg3dY + 2.85f * pg3dScale;
                pg3dTrail[pg3dTrailHead].z = pg3dZ + wz * side;
                pg3dTrail[pg3dTrailHead].maxLife = 0.9f;
                pg3dTrail[pg3dTrailHead].life = 0.9f;
                pg3dTrailHead = (pg3dTrailHead + 1) % PG3D_MAX_TRAIL;
            }
        }
    }
}

void initCity() {
    float px[6] = {0, -48, -26, 0, 26, 48};
    float pz[6] = {0, -16, -36, -44, -36, -16};
    for (int j = OXYGEN; j <= REPAIR; j++) {
        bPos[j].x = px[j];
        bPos[j].z = pz[j];
        bRot[j] = atan2(-px[j], -pz[j]) * 180.0f / PI_F;     // door looks at the plaza
    }
}
void doorWorld(int j, float& x, float& z) {
    float h = bRot[j] * PI_F / 180.0f;
    x = bPos[j].x + DOOR_OFF * sin(h);
    z = bPos[j].z + DOOR_OFF * cos(h);
}
void bldBegin(int j) {
    glPushMatrix();
    glTranslatef(bPos[j].x, 0, bPos[j].z);
    glRotatef(bRot[j], 0, 1, 0);
}
void bldEnd() { glPopMatrix(); }
bool nearBld(float x, float z, float m) {
    for (int j = OXYGEN; j <= REPAIR; j++) {
        float dx = x - bPos[j].x, dz = z - bPos[j].z;
        if (dx * dx + dz * dz < m * m) return true;
    }
    return false;
}

// ======================================================================
//  2D helpers
// ======================================================================
void drawText(sf::RenderWindow& w, const string& s, float x, float y, int size = 22,
              sf::Color c = sf::Color::White) {
    sf::Text t(s, font, size);
    t.setPosition(x, y);
    t.setFillColor(c);
    w.draw(t);
}
bool hit(float x, float y, float w, float h, sf::Vector2f m) {
    return m.x >= x && m.x <= x + w && m.y >= y && m.y <= y + h;
}
void rect2(sf::RenderWindow& w, float x, float y, float rw, float rh, sf::Color c) {
    sf::RectangleShape r(sf::Vector2f(rw, rh));
    r.setPosition(x, y);
    r.setFillColor(c);
    w.draw(r);
}
void drawButton(sf::RenderWindow& w, const string& label, float x, float y,
                float bw, float bh, bool enabled = true) {
    sf::RectangleShape r(sf::Vector2f(bw, bh));
    r.setPosition(x, y);
    r.setFillColor(enabled ? sf::Color(170, 70, 40) : sf::Color(90, 60, 55));
    r.setOutlineThickness(2);
    r.setOutlineColor(sf::Color(255, 190, 140, 120));
    w.draw(r);
    drawText(w, label, x + 12, y + bh / 2 - 15, 20);
}

// ======================================================================
//  3D primitives (OpenGL fixed pipeline)
// ======================================================================
void lit(bool on) { if (on) glEnable(GL_LIGHTING); else glDisable(GL_LIGHTING); }
void dmask(bool on) { glDepthMask(on ? GL_TRUE : GL_FALSE); }
void col(sf::Color c) { glColor4ub(c.r, c.g, c.b, c.a); }

void box(float x, float y, float z, float w, float h, float d, sf::Color c) {
    float x0 = x - w / 2, x1 = x + w / 2, y0 = y, y1 = y + h, z0 = z - d / 2, z1 = z + d / 2;
    col(c);
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);  glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1); glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
    glNormal3f(0, 0, -1); glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0); glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
    glNormal3f(1, 0, 0);  glVertex3f(x1, y0, z1); glVertex3f(x1, y0, z0); glVertex3f(x1, y1, z0); glVertex3f(x1, y1, z1);
    glNormal3f(-1, 0, 0); glVertex3f(x0, y0, z0); glVertex3f(x0, y0, z1); glVertex3f(x0, y1, z1); glVertex3f(x0, y1, z0);
    glNormal3f(0, 1, 0);  glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1); glVertex3f(x1, y1, z0); glVertex3f(x0, y1, z0);
    glNormal3f(0, -1, 0); glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0); glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glEnd();
}
void boxU(float x, float y, float z, float w, float h, float d, sf::Color c) {   // unlit / glowing
    lit(false);
    box(x, y, z, w, h, d, c);
    lit(true);
}

void sphere(float x, float y, float z, float r, sf::Color c,
            float sx = 1, float sy = 1, float sz = 1, bool upperOnly = false) {
    const int ST = 10, SL = 16;
    int stEnd = upperOnly ? ST / 2 : ST;
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);
    col(c);
    for (int i = 0; i < stEnd; i++) {
        float p0 = PI_F * i / ST, p1 = PI_F * (i + 1) / ST;
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= SL; j++) {
            float t = 2 * PI_F * j / SL;
            float x0 = sin(p0) * cos(t), y0 = cos(p0), z0 = sin(p0) * sin(t);
            float x1 = sin(p1) * cos(t), y1 = cos(p1), z1 = sin(p1) * sin(t);
            glNormal3f(x0, y0, z0); glVertex3f(r * x0, r * y0, r * z0);
            glNormal3f(x1, y1, z1); glVertex3f(r * x1, r * y1, r * z1);
        }
        glEnd();
    }
    glPopMatrix();
}
void sphereU(float x, float y, float z, float r, sf::Color c) {
    lit(false);
    sphere(x, y, z, r, c);
    lit(true);
}

void cyl(float x, float y, float z, float r, float h, sf::Color c) {
    const int SL = 18;
    col(c);
    glBegin(GL_QUAD_STRIP);
    for (int j = 0; j <= SL; j++) {
        float a = 2 * PI_F * j / SL;
        glNormal3f(cos(a), 0, sin(a));
        glVertex3f(x + r * cos(a), y, z + r * sin(a));
        glVertex3f(x + r * cos(a), y + h, z + r * sin(a));
    }
    glEnd();
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 1, 0);
    glVertex3f(x, y + h, z);
    for (int j = 0; j <= SL; j++) {
        float a = 2 * PI_F * j / SL;
        glVertex3f(x + r * cos(a), y + h, z + r * sin(a));
    }
    glEnd();
}
void cylU(float x, float y, float z, float r, float h, sf::Color c) {
    lit(false);
    cyl(x, y, z, r, h, c);
    lit(true);
}

void cone(float x, float y, float z, float r, float h, sf::Color c) {
    const int SL = 20;
    col(c);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 1, 0);
    glVertex3f(x, y + h, z);
    for (int j = 0; j <= SL; j++) {
        float a = 2 * PI_F * j / SL;
        glNormal3f(cos(a) * h, r, sin(a) * h);
        glVertex3f(x + r * cos(a), y, z + r * sin(a));
    }
    glEnd();
}

void disc(float x, float y, float z, float r, sf::Color c) {
    const int SL = 32;
    col(c);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 1, 0);
    glVertex3f(x, y, z);
    for (int j = 0; j <= SL; j++) {
        float a = 2 * PI_F * j / SL;
        glVertex3f(x + r * cos(a), y, z + r * sin(a));
    }
    glEnd();
}
void ring(float r0, float r1, float y, sf::Color c) {
    const int SL = 64;
    col(c);
    glBegin(GL_QUAD_STRIP);
    glNormal3f(0, 1, 0);
    for (int j = 0; j <= SL; j++) {
        float a = 2 * PI_F * j / SL;
        glVertex3f(r0 * cos(a), y, r0 * sin(a));
        glVertex3f(r1 * cos(a), y, r1 * sin(a));
    }
    glEnd();
}

// pipe / tube between two points
void tube(float x0, float y0, float z0, float x1, float y1, float z1, float r, sf::Color c) {
    float dx = x1 - x0, dy = y1 - y0, dz = z1 - z0;
    float L = sqrt(dx * dx + dy * dy + dz * dz);
    if (L < 0.001f) return;
    float cs = dy / L;
    if (cs > 1) cs = 1;
    if (cs < -1) cs = -1;
    float ang = acos(cs) * 180.0f / PI_F;
    glPushMatrix();
    glTranslatef(x0, y0, z0);
    if (fabs(dx) + fabs(dz) > 0.0001f) glRotatef(ang, dz, 0, -dx);
    else if (dy < 0) glRotatef(180, 1, 0, 0);
    cyl(0, 0, 0, r, L, c);
    glPopMatrix();
}

// faceted (low-poly) hill / mountain
void lowPoly(float x, float z, float r, float h, int seed, sf::Color c) {
    const int N = 8;
    float px[N + 1], pz[N + 1];
    for (int i = 0; i < N; i++) {
        float a = 2 * PI_F * i / N, rr = r * (0.7f + 0.6f * hsh(seed * 13 + i));
        px[i] = x + rr * cos(a);
        pz[i] = z + rr * sin(a);
    }
    px[N] = px[0];
    pz[N] = pz[0];
    float ax = x + r * 0.3f * (hsh(seed) - 0.5f), az = z + r * 0.3f * (hsh(seed + 5) - 0.5f), ay = h;
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < N; i++) {
        float e1x = px[i] - ax, e1y = -ay, e1z = pz[i] - az;
        float e2x = px[i + 1] - ax, e2y = -ay, e2z = pz[i + 1] - az;
        float nx = e1y * e2z - e1z * e2y, ny = e1z * e2x - e1x * e2z, nz = e1x * e2y - e1y * e2x;
        if (ny < 0) { nx = -nx; ny = -ny; nz = -nz; }
        float sh = 0.72f + 0.5f * hsh(seed * 7 + i);
        col(C((int)fmin(255, c.r * sh), (int)fmin(255, c.g * sh), (int)fmin(255, c.b * sh)));
        glNormal3f(nx, ny, nz);
        glVertex3f(ax, ay, az);
        glVertex3f(px[i], -0.3f, pz[i]);
        glVertex3f(px[i + 1], -0.3f, pz[i + 1]);
    }
    glEnd();
}

void shadow(float x, float z, float r) {              // soft blob shadow on the ground
    lit(false);
    dmask(false);
    disc(x, 0.04f, z, r, sf::Color(0, 0, 0, 80));
    dmask(true);
    lit(true);
}

// ======================================================================
//  3D Paraglider with real pilot face (pilot_face.png)
// ======================================================================
void drawAstronaut(float fx, float fy, float fz, float heading, sf::Color suit, sf::Color accent,
                   bool walking, bool working, float phase, float s, int job);

void drawStandingPilot(float x, float z, bool moving, bool isActive) {
    // Draw soft Martian footstep dust puffs behind the boots
    lit(false);
    dmask(false);
    for (int i = 0; i < MAX_DUST; i++) {
        if (footDust[i].life <= 0.0f) continue;
        float a = footDust[i].life / footDust[i].maxLife;
        sphere(footDust[i].x, footDust[i].y, footDust[i].z, 0.22f + 0.35f * (1.0f - a),
               sf::Color(200, 130, 95, (sf::Uint8)(85.0f * a)));
    }
    dmask(true);
    lit(true);

    // Dynamic ground contact shadow under boots (larger standing/walking size!)
    shadow(x, z, moving ? 2.55f : 2.40f);

    float bob  = moving ? fabs(sin(pilotWalkTime * 9.5f)) * 0.18f : 0.0f;
    float tilt = moving ? (pilotFacingRight ? -3.0f : 3.0f) + sin(pilotWalkTime * 9.5f) * 2.2f : 0.0f;

    float toCamX = lastCamEX - x;
    float toCamZ = lastCamEZ - z;
    float faceYaw = atan2(toCamX, toCamZ) * 180.0f / PI_F;

    // Bigger hero scale once landed & walking so you stand out clearly!
    float w = moving ? 5.85f : 5.60f;
    float h = moving ? 8.78f : 8.40f;
    float hw = w * 0.5f;

    // Smooth stride alternation between standing passing frame and full stride frame
    bool useStride = moving && hasPilotWalk && (sin(pilotWalkTime * 9.5f) > -0.15f);
    sf::Texture* curTex = useStride ? &pilotWalkTex : (hasPilotStand ? &pilotStandTex : &pilotFaceTex);
    bool mirror = (moving && useStride && !pilotFacingRight);

    glPushMatrix();
    glTranslatef(x, bob, z);
    glRotatef(faceYaw, 0, 1, 0);
    glRotatef(tilt, 0, 0, 1);

    if (hasPilotStand || hasPilotWalk || hasPilotFace) {
        glDisable(GL_LIGHTING);
        glDisable(GL_FOG);
        glEnable(GL_TEXTURE_2D);
        glEnable(GL_ALPHA_TEST);
        glAlphaFunc(GL_GREATER, 0.25f);
        sf::Texture::bind(curTex);
        glColor4f(1.0f, 0.97f, 0.94f, 1.0f);

        float u0 = mirror ? 1.0f : 0.0f;
        float u1 = mirror ? 0.0f : 1.0f;
        glBegin(GL_QUADS);
        glTexCoord2f(u0, 1.0f); glVertex3f(-hw, 0.0f, 0.0f);
        glTexCoord2f(u1, 1.0f); glVertex3f( hw, 0.0f, 0.0f);
        glTexCoord2f(u1, 0.0f); glVertex3f( hw, h,    0.0f);
        glTexCoord2f(u0, 0.0f); glVertex3f(-hw, h,    0.0f);
        glEnd();

        sf::Texture::bind(NULL);
        glDisable(GL_ALPHA_TEST);
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_FOG);
        glEnable(GL_LIGHTING);
    } else {
        drawAstronaut(0, 0, 0, 0, C(65, 82, 58), C(235, 190, 65), moving, false, 0, 1.25f, 0);
    }
    glPopMatrix();

    if (isActive) {
        glPushMatrix();
        glTranslatef(x, h + 0.85f + 0.15f * sin(gt * 5), z);
        glRotatef(180, 1, 0, 0);
        glRotatef(gt * 120, 0, 1, 0);
        cone(0, 0, 0, 0.3f, 0.55f, C(255, 230, 80));
        glPopMatrix();
    }
}

void drawSquadMemberStanding(SquadMember& m) {
    shadow(m.x, m.z, m.moving ? 2.15f : 2.00f);
    if (m.hasStand || m.hasWalk || m.hasBody) {
        float bob  = m.moving ? fabs(sin(m.walkTime * 9.2f)) * 0.14f : 0.0f;
        float tilt = m.moving ? (m.facingRight ? -2.8f : 2.8f) + sin(m.walkTime * 9.2f) * 2.0f : 0.0f;
        float toCamX = lastCamEX - m.x;
        float toCamZ = lastCamEZ - m.z;
        float faceYaw = atan2(toCamX, toCamZ) * 180.0f / PI_F;
        float w = m.moving ? 5.15f : 4.90f, h = m.moving ? 7.72f : 7.35f, hw = w * 0.5f;
        bool useStride = m.moving && m.hasWalk && (sin(m.walkTime * 9.2f) > -0.15f);
        sf::Texture* curTex = useStride ? &m.walkTex : (m.hasStand ? &m.standTex : &m.bodyTex);
        bool mirror = (m.moving && useStride && !m.facingRight);

        glPushMatrix();
        glTranslatef(m.x, bob, m.z);
        glRotatef(faceYaw, 0, 1, 0);
        glRotatef(tilt, 0, 0, 1);
        glDisable(GL_LIGHTING);
        glDisable(GL_FOG);
        glEnable(GL_TEXTURE_2D);
        glEnable(GL_ALPHA_TEST);
        glAlphaFunc(GL_GREATER, 0.25f);
        sf::Texture::bind(curTex);
        glColor4f(1.0f, 0.97f, 0.94f, 1.0f);
        float u0 = mirror ? 1.0f : 0.0f;
        float u1 = mirror ? 0.0f : 1.0f;
        glBegin(GL_QUADS);
        glTexCoord2f(u0, 1.0f); glVertex3f(-hw, 0.0f, 0.0f);
        glTexCoord2f(u1, 1.0f); glVertex3f( hw, 0.0f, 0.0f);
        glTexCoord2f(u1, 0.0f); glVertex3f( hw, h,    0.0f);
        glTexCoord2f(u0, 0.0f); glVertex3f(-hw, h,    0.0f);
        glEnd();
        sf::Texture::bind(NULL);
        glDisable(GL_ALPHA_TEST);
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_FOG);
        glEnable(GL_LIGHTING);
        glPopMatrix();
    } else {
        // Placeholder distinct 3D astronaut until user sends friend photos!
        drawAstronaut(m.x, 0, m.z, m.heading, m.suitColor, m.accentColor,
                      m.moving, false, m.walkTime, 1.18f, 0);
    }
}

void drawSquadParaglider(SquadMember& m, int idx) {
    float shScale = 2.8f + m.y * 0.12f;
    float shAlpha = 72.0f * pg3dClamp01(1.0f - (m.y - 3.0f) / 30.0f);
    if (shAlpha > 8.0f) {
        lit(false);
        dmask(false);
        disc(m.x, 0.09f, m.z, shScale, sf::Color(0, 0, 0, (sf::Uint8)shAlpha));
        dmask(true);
        lit(true);
    }

    glPushMatrix();
    glTranslatef(m.x, m.y, m.z);
    glRotatef(m.yaw, 0, 1, 0);
    glRotatef(m.pitch, 1, 0, 0);
    glRotatef(m.roll, 0, 0, 1);
    glScalef(m.scale, m.scale, m.scale);

    float breathe = sin(pg3dTime * 4.2f + idx) * 0.05f;
    const int CELLS = 8;
    const float SPAN_HALF = 3.45f;
    const float ARCH_Y = 3.55f + breathe;
    const float ARCH_DROP = 0.82f;
    const float CHORD_LEAD = 1.05f;
    const float CHORD_TRAIL = -0.90f;
    const float THICK = 0.32f;

    // Suspension lines
    lit(false);
    glLineWidth(1.4f);
    glBegin(GL_LINES);
    glColor4ub(235, 238, 246, 210);
    for (int i = 0; i <= CELLS; i++) {
        float u = (float)i / CELLS;
        float ang = (u - 0.5f) * 1.65f;
        float wx = sin(ang) * SPAN_HALF;
        float wy = ARCH_Y - (1.0f - cos(ang)) * ARCH_DROP * 1.7f - 0.08f;
        float hx = (u < 0.5f) ? -0.45f : 0.45f;
        glVertex3f(hx, 0.65f, 0.02f);
        glVertex3f(wx, wy, CHORD_LEAD * 0.5f);
        glVertex3f(hx, 0.65f, -0.02f);
        glVertex3f(wx, wy, CHORD_TRAIL * 0.45f);
    }
    glEnd();
    lit(true);

    // Distinct multi-cell colored wing per friend
    for (int i = 0; i < CELLS; i++) {
        float u0 = (float)i / CELLS;
        float u1 = (float)(i + 1) / CELLS;
        float a0 = (u0 - 0.5f) * 1.65f;
        float a1 = (u1 - 0.5f) * 1.65f;
        float x0 = sin(a0) * SPAN_HALF;
        float x1 = sin(a1) * SPAN_HALF;
        float y0 = ARCH_Y - (1.0f - cos(a0)) * ARCH_DROP * 1.7f;
        float y1 = ARCH_Y - (1.0f - cos(a1)) * ARCH_DROP * 1.7f;
        float zL0 = CHORD_LEAD, zL1 = CHORD_LEAD;
        float zT0 = CHORD_TRAIL, zT1 = CHORD_TRAIL;
        sf::Color fill = (i % 2 == 0) ? m.wingPrimary : m.wingSecondary;
        if (i == 0 || i == CELLS - 1) fill = C(44, 42, 54);
        col(fill);
        glBegin(GL_QUADS);
        glNormal3f(0, 1, 0);
        glVertex3f(x0, y0 + THICK * 0.6f, zL0);
        glVertex3f(x1, y1 + THICK * 0.6f, zL1);
        glVertex3f(x1, y1 + 0.05f, zT1);
        glVertex3f(x0, y0 + 0.05f, zT0);
        glNormal3f(0, -1, 0);
        glVertex3f(x0, y0 - THICK * 0.1f, zL0);
        glVertex3f(x0, y0, zT0);
        glVertex3f(x1, y1, zT1);
        glVertex3f(x1, y1 - THICK * 0.1f, zL1);
        glEnd();
    }

    // Companion body (uses friendN_body.png if provided, else distinct 3D astronaut)
    if (m.hasBody) {
        float toCamX = lastCamEX - m.x;
        float toCamZ = lastCamEZ - m.z;
        float camFacingYaw = atan2(toCamX, toCamZ) * 180.0f / PI_F;
        float relYaw = fmod(camFacingYaw - m.yaw + 540.0f, 360.0f) - 180.0f;
        float bw = 2.45f, bh = 3.68f, bbot = -1.2f, btop = bbot + bh;
        glPushMatrix();
        glRotatef(relYaw * 0.85f, 0, 1, 0);
        glDisable(GL_LIGHTING);
        glDisable(GL_FOG);
        glEnable(GL_TEXTURE_2D);
        glEnable(GL_ALPHA_TEST);
        glAlphaFunc(GL_GREATER, 0.25f);
        sf::Texture::bind(&m.bodyTex);
        glColor4f(1.0f, 0.97f, 0.94f, 1.0f);
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-bw * 0.5f, bbot, 0.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f( bw * 0.5f, bbot, 0.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f( bw * 0.5f, btop, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-bw * 0.5f, btop, 0.0f);
        glEnd();
        sf::Texture::bind(NULL);
        glDisable(GL_ALPHA_TEST);
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_FOG);
        glEnable(GL_LIGHTING);
        glPopMatrix();
    } else {
        drawAstronaut(0, -1.05f, 0, 0, m.suitColor, m.accentColor, false, false, pg3dTime + idx, 1.15f, 0);
    }
    glPopMatrix();
}

void drawParaglider3D() {
    // Once landed, ALL 3 parachutes disappear: you stand bigger & both friends follow behind you!
    if (pg3dPhase == 2) {
        drawStandingPilot(pilotX, pilotZ, pilotMoving, (screen == GAME && activeChar == 1));
        for (int i = 0; i < NUM_SQUAD; i++) drawSquadMemberStanding(squad[i]);
        return;
    }

    // Draw the 2 companion paragliders in V-formation behind you (total 3 paratroopers!)
    for (int i = 0; i < NUM_SQUAD; i++) drawSquadParaglider(squad[i], i);

    // 1. Ground shadow beneath the leader paraglider
    float shScale = 3.4f + pg3dY * 0.14f;
    float shAlpha = 88.0f * pg3dClamp01(1.0f - (pg3dY - 3.0f) / 30.0f);
    if (shAlpha > 8.0f) {
        lit(false);
        dmask(false);
        disc(pg3dX, 0.09f, pg3dZ, shScale, sf::Color(0, 0, 0, (sf::Uint8)shAlpha));
        dmask(true);
        lit(true);
    }

    // 2. Wingtip slipstream trails
    lit(false);
    dmask(false);
    for (int i = 0; i < PG3D_MAX_TRAIL; i++) {
        if (pg3dTrail[i].life <= 0.0f) continue;
        float a = pg3dTrail[i].life / pg3dTrail[i].maxLife;
        float r = 0.18f + 0.28f * (1.0f - a);
        sphere(pg3dTrail[i].x, pg3dTrail[i].y, pg3dTrail[i].z, r,
               sf::Color(255, 226, 198, (sf::Uint8)(95.0f * a)));
    }
    dmask(true);
    lit(true);

    // 3. Leader Paraglider assembly (+Z faces viewer during entrance)
    glPushMatrix();
    glTranslatef(pg3dX, pg3dY, pg3dZ);
    glRotatef(pg3dYaw, 0, 1, 0);
    glRotatef(pg3dPitch, 1, 0, 0);
    glRotatef(pg3dRoll, 0, 0, 1);
    glScalef(pg3dScale, pg3dScale, pg3dScale);

    float breathe = sin(pg3dTime * 4.5f) * 0.05f;
    const int CELLS = 10;
    const float SPAN_HALF = 3.85f;
    const float ARCH_Y = 3.75f + breathe;
    const float ARCH_DROP = 0.90f;
    const float CHORD_LEAD = 1.15f;
    const float CHORD_TRAIL = -1.00f;
    const float THICK = 0.36f;

    const float bodyW = 2.75f;
    const float bodyH = 4.12f;
    const float bodyBotY = -1.35f;
    const float bodyTopY = bodyBotY + bodyH;
    const float riserLX = -0.246f * bodyW;
    const float riserRX =  0.254f * bodyW;
    const float riserY  = bodyTopY - 0.107f * bodyH;

    // Suspension riser lines
    lit(false);
    glLineWidth(1.6f);
    glBegin(GL_LINES);
    glColor4ub(238, 240, 248, 225);
    for (int i = 0; i <= CELLS; i++) {
        float u = (float)i / CELLS;
        float ang = (u - 0.5f) * 1.65f;
        float wx = sin(ang) * SPAN_HALF;
        float wy = ARCH_Y - (1.0f - cos(ang)) * ARCH_DROP * 1.75f - 0.08f;
        float hx = (u < 0.5f) ? riserLX : riserRX;
        float hy = isFullBodyTex ? riserY : 0.48f;
        glVertex3f(hx, hy, 0.02f);
        glVertex3f(wx, wy, CHORD_LEAD * 0.55f);
        glVertex3f(hx, hy, -0.02f);
        glVertex3f(wx, wy, CHORD_TRAIL * 0.45f);
    }
    glEnd();
    lit(true);

    sf::Color cOrange = C(228, 92, 40);
    sf::Color cGold   = C(245, 198, 84);
    sf::Color cCream  = C(246, 238, 224);
    sf::Color cSlate  = C(48, 42, 56);
    sf::Color cMouth  = C(22, 18, 26);

    for (int i = 0; i < CELLS; i++) {
        float u0 = (float)i / CELLS;
        float u1 = (float)(i + 1) / CELLS;
        float a0 = (u0 - 0.5f) * 1.65f;
        float a1 = (u1 - 0.5f) * 1.65f;
        float x0 = sin(a0) * SPAN_HALF;
        float x1 = sin(a1) * SPAN_HALF;
        float y0 = ARCH_Y - (1.0f - cos(a0)) * ARCH_DROP * 1.75f + sin(pg3dTime * 4.8f + i) * 0.025f;
        float y1 = ARCH_Y - (1.0f - cos(a1)) * ARCH_DROP * 1.75f + sin(pg3dTime * 4.8f + i + 1) * 0.025f;
        float sweep0 = -fabs(u0 - 0.5f) * 0.80f;
        float sweep1 = -fabs(u1 - 0.5f) * 0.80f;
        float tFactor0 = 1.0f - 0.40f * pow(fabs(u0 - 0.5f) * 2.0f, 1.8f);
        float tFactor1 = 1.0f - 0.40f * pow(fabs(u1 - 0.5f) * 2.0f, 1.8f);
        float zL0 = CHORD_LEAD * tFactor0 + sweep0, zL1 = CHORD_LEAD * tFactor1 + sweep1;
        float zM0 = 0.20f * tFactor0 + sweep0, zM1 = 0.20f * tFactor1 + sweep1;
        float zT0 = CHORD_TRAIL * tFactor0 + sweep0, zT1 = CHORD_TRAIL * tFactor1 + sweep1;
        float h0 = THICK * tFactor0, h1 = THICK * tFactor1;
        sf::Color fill = cCream;
        if (i == 0 || i == 9) fill = cSlate;
        else if (i == 1 || i == 8) fill = cOrange;
        else if (i == 2 || i == 7) fill = cGold;
        else if (i == 4 || i == 5) fill = cOrange;
        col(fill);
        glBegin(GL_QUADS);
        glNormal3f(0, 0.85f, 0.52f);
        glVertex3f(x0, y0 + h0 * 0.35f, zL0); glVertex3f(x1, y1 + h1 * 0.35f, zL1);
        glVertex3f(x1, y1 + h1, zM1);         glVertex3f(x0, y0 + h0, zM0);
        glNormal3f(0, 0.92f, -0.38f);
        glVertex3f(x0, y0 + h0, zM0);         glVertex3f(x1, y1 + h1, zM1);
        glVertex3f(x1, y1 + 0.04f, zT1);      glVertex3f(x0, y0 + 0.04f, zT0);
        glNormal3f(0, -1, 0);
        glVertex3f(x0, y0 - h0 * 0.20f, zL0); glVertex3f(x0, y0 - 0.02f, zT0);
        glVertex3f(x1, y1 - 0.02f, zT1);      glVertex3f(x1, y1 - h1 * 0.20f, zL1);
        glEnd();
        col(cMouth);
        glBegin(GL_QUADS);
        glNormal3f(0, 0, 1);
        glVertex3f(x0 + 0.04f, y0 - h0 * 0.16f, zL0 + 0.01f);
        glVertex3f(x1 - 0.04f, y1 - h1 * 0.16f, zL1 + 0.01f);
        glVertex3f(x1 - 0.04f, y1 + h1 * 0.28f, zL1 + 0.01f);
        glVertex3f(x0 + 0.04f, y0 + h0 * 0.28f, zL0 + 0.01f);
        glEnd();
    }

    // Leader full-body cutout (pilot_body.png)
    if (hasPilotFace && isFullBodyTex) {
        float toCamX = lastCamEX - pg3dX;
        float toCamZ = lastCamEZ - pg3dZ;
        float camFacingYaw = atan2(toCamX, toCamZ) * 180.0f / PI_F;
        float relYaw = fmod(camFacingYaw - pg3dYaw + 540.0f, 360.0f) - 180.0f;
        glPushMatrix();
        glRotatef(relYaw * 0.85f, 0, 1, 0);
        glRotatef(sin(pg3dTime * 2.6f) * 3.5f, 1, 0, 0);
        glDisable(GL_LIGHTING); glDisable(GL_FOG);
        glEnable(GL_TEXTURE_2D); glEnable(GL_ALPHA_TEST);
        glAlphaFunc(GL_GREATER, 0.25f);
        sf::Texture::bind(&pilotFaceTex);
        glColor4f(1.0f, 0.97f, 0.94f, 1.0f);
        float hw = bodyW * 0.5f;
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-hw, bodyBotY, 0.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f( hw, bodyBotY, 0.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f( hw, bodyTopY, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-hw, bodyTopY, 0.0f);
        glEnd();
        sf::Texture::bind(NULL);
        glDisable(GL_ALPHA_TEST); glDisable(GL_TEXTURE_2D);
        glEnable(GL_FOG); glEnable(GL_LIGHTING);
        glPopMatrix();
    } else {
        drawAstronaut(0, -1.05f, 0, 0, C(65, 82, 58), C(235, 190, 65), false, false, pg3dTime, 1.25f, 0);
    }

    glPopMatrix();
}

void drawTool(int job, float sn, float u, float phase) {      // drawn in the right-arm frame
    glPushMatrix();
    glTranslatef(0, -0.62f, 0);                                // the hand
    if (job == REPAIR) {                                       // hammer
        glRotatef(-70 * u, 1, 0, 0);
        box(0, -0.5f, 0, 0.07f, 0.5f, 0.07f, C(120, 80, 40));
        box(0, -0.6f, 0, 0.3f, 0.16f, 0.16f, C(165, 165, 175));
        if (u < 0.15f) {                                       // sparks on hit
            lit(false);
            for (int n = 0; n < 4; n++)
                sphere((n - 1.5f) * 0.1f, -0.75f + fabs(sin(gt * 60 + n * 2)) * 0.25f, 0.1f, 0.04f, C(255, 220, 80));
            lit(true);
        }
    } else if (job == FOOD) {                                  // hoe
        glRotatef(-35 - 35 * u, 1, 0, 0);
        box(0, -0.9f, 0, 0.07f, 0.9f, 0.07f, C(120, 80, 40));
        box(0, -0.98f, 0.1f, 0.3f, 0.06f, 0.2f, C(190, 190, 200));
    } else if (job == POWER) {                                 // power tool + spark
        glRotatef(-20, 1, 0, 0);
        box(0, -0.35f, 0, 0.16f, 0.35f, 0.16f, C(235, 200, 50));
        if (sin(gt * 25 + phase) > 0) {
            lit(false);
            sphere(0, -0.42f, 0.15f, 0.09f, C(255, 240, 120));
            box(0.08f, -0.5f, 0.15f, 0.03f, 0.2f, 0.03f, C(255, 230, 80));
            box(-0.08f, -0.45f, 0.15f, 0.03f, 0.15f, 0.03f, C(255, 230, 80));
            lit(true);
        }
    } else if (job == WATER) {                                 // bucket + drops
        box(0, -0.3f, 0, 0.3f, 0.26f, 0.3f, C(70, 130, 230));
        lit(false);
        for (int n = 0; n < 3; n++) {
            float t = fmod(gt * 1.5f + n * 0.33f + phase, 1.0f);
            sphere((n - 1) * 0.08f, -0.35f - t * 1.0f, 0, 0.05f, ca(C(150, 200, 255), 255 * (1 - t)));
        }
        lit(true);
    } else if (job == OXYGEN) {                                // canister + bubbles
        cyl(0, -0.55f, 0, 0.1f, 0.5f, C(190, 235, 250));
        cyl(0, -0.08f, 0, 0.04f, 0.1f, C(130, 130, 145));
        sphere(0, -0.3f, 0.1f, 0.03f, C(80, 230, 120));
        lit(false);
        for (int n = 0; n < 3; n++) {
            float t = fmod(gt * 0.8f + n * 0.33f + phase * 0.1f, 1.0f);
            sphere(sin(gt * 3 + n) * 0.1f, 0.1f + t * 1.0f, 0.05f, 0.06f, ca(C(200, 240, 255), 200 * (1 - t)));
        }
        lit(true);
    }
    glPopMatrix();
}

void drawAstronaut(float fx, float fy, float fz, float heading, sf::Color suit, sf::Color accent,
                   bool walking, bool working, float phase, float s, int job) {
    float sw = sin(gt * 14 + phase);
    float sn = sin(gt * (running ? 14.0f : 6.0f) + phase);
    float u = 0.5f + 0.5f * sn;
    bool doJob = working && job != 0;

    shadow(fx, fz, 0.6f * s);
    glPushMatrix();
    glTranslatef(fx, fy, fz);
    glRotatef(heading, 0, 1, 0);
    glScalef(s, s, s);

    sf::Color legC = C(215, 215, 222), boot = C(60, 60, 70), white = C(240, 240, 245);
    float l1 = 0, l2 = 0;
    if (walking) { l1 = sw > 0 ? 0.25f * sw : 0; l2 = sw < 0 ? -0.25f * sw : 0; }
    box(-0.17f, l1, 0, 0.26f, 0.55f, 0.28f, legC);
    box(0.17f, l2, 0, 0.26f, 0.55f, 0.28f, legC);
    box(-0.17f, l1, 0.06f, 0.28f, 0.14f, 0.42f, boot);
    box(0.17f, l2, 0.06f, 0.28f, 0.14f, 0.42f, boot);
    box(0, 0.55f, 0, 0.7f, 0.75f, 0.45f, suit);
    box(0, 0.86f, 0, 0.72f, 0.14f, 0.47f, accent);
    box(0, 0.62f, -0.33f, 0.5f, 0.62f, 0.22f, C(160, 160, 172));
    sphere(0, 1.62f, 0, 0.38f, white);
    sphere(0, 1.64f, 0.17f, 0.27f, C(25, 45, 90), 1.0f, 0.8f, 0.75f);
    box(0, 1.97f, 0, 0.1f, 0.14f, 0.1f, accent);

    float ang = 0, angL = 0;
    if (doJob) {
        if (job == FOOD)        ang = -(25 + sn * 35);
        else if (job == REPAIR) ang = -(30 + sn * 40);
        else if (job == WATER)  ang = -(40 + sn * 6);
        else if (job == OXYGEN) ang = -(35 + sn * 5);
        else                    ang = -(30 + sn * 8);
        angL = -ang * 0.3f;
    } else if (walking) { ang = sw * 35; angL = -ang; }

    glPushMatrix();
    glTranslatef(-0.46f, 1.22f, 0);
    glRotatef(angL, 1, 0, 0);
    box(0, -0.62f, 0, 0.2f, 0.62f, 0.2f, suit);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.46f, 1.22f, 0);
    glRotatef(ang, 1, 0, 0);
    box(0, -0.62f, 0, 0.2f, 0.62f, 0.2f, suit);
    if (doJob) drawTool(job, sn, u, phase);
    glPopMatrix();

    glPopMatrix();
}

void drawRover(float x, float y, float z, float heading, float s) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(heading, 0, 1, 0);
    glScalef(s, s, s);
    box(0, 0.5f, 0, 2.2f, 0.7f, 3.4f, C(205, 205, 214));
    box(0, 1.2f, -0.4f, 1.8f, 0.7f, 1.8f, C(180, 185, 195));
    boxU(0, 1.3f, 0.52f, 1.5f, 0.45f, 0.05f, C(120, 200, 240));
    for (int i = -1; i <= 1; i++)
        for (int sx = -1; sx <= 1; sx += 2)
            sphere(sx * 1.25f, 0.5f, i * 1.2f, 0.5f, C(40, 40, 48), 0.45f, 1, 1);
    cyl(0.6f, 1.9f, -1.0f, 0.04f, 1.0f, C(150, 150, 160));
    sphereU(0.6f, 2.95f, -1.0f, 0.1f, (sin(gt * 5) > 0) ? C(255, 80, 60) : C(110, 40, 30));
    glPopMatrix();
}

// ======================================================================
//  CITY: building parts
// ======================================================================
// door with frame + sign + ramp. zf = z of the front face
void portal(int j, float zf) {
    sf::Color yel = C(235, 190, 40);
    box(0, 0, zf + 0.06f, 3.6f, 3.8f, 0.3f, C(40, 42, 52));
    boxU(0, 0.2f, zf + 0.22f, 2.8f, 3.0f, 0.05f, running ? C(170, 255, 210) : C(60, 150, 110));
    box(-2.0f, 0, zf + 0.1f, 0.35f, 4.2f, 0.5f, yel);
    box(2.0f, 0, zf + 0.1f, 0.35f, 4.2f, 0.5f, yel);
    box(0, 4.0f, zf + 0.1f, 4.35f, 0.4f, 0.5f, yel);
    box(0, 4.6f, zf + 0.1f, 4.6f, 0.8f, 0.3f, jobColor(j));
    box(0, 0, zf + 2.0f, 6.0f, 0.12f, 4.0f, C(112, 112, 122));
    for (int n = 0; n < 6; n++)
        box(-2.5f + n * 1.0f, 0.12f, zf + 3.9f, 1.0f, 0.03f, 0.3f, (n % 2 == 0) ? yel : C(35, 35, 35));
}

// main hall: w (x) x h (y) x d (z), door on +z
void hall(float w, float h, float d, sf::Color wall, sf::Color trim, int j) {
    float zf = d / 2, top = 0.7f + h;
    sf::Color wc = running ? C(255, 240, 170) : C(110, 200, 235);
    box(0, 0, 0, w + 0.8f, 0.7f, d, C(95, 95, 105));                  // plinth
    box(0, 0.7f, 0, w, h, d, wall);                                   // body
    box(0, top, 0, w + 0.8f, 0.5f, d + 0.8f, trim);                   // roof slab
    box(0, top + 0.5f, 0, w - 2.0f, 0.2f, d - 2.0f, C(140, 142, 152)); // roof deck
    box(0, 0.7f + h * 0.45f, zf + 0.02f, w, 0.14f, 0.04f, jobColor(j)); // colour band
    for (float x = -w / 2 + 1.5f; x < w / 2; x += 2.0f)               // wall seams
        if (fabs(x) > 2.6f) box(x, 0.7f, zf + 0.02f, 0.08f, h, 0.04f, C(135, 138, 148));
    float x0 = 2.9f, x1 = w / 2 - 0.8f, cx = (x0 + x1) / 2, ww = x1 - x0;
    boxU(-cx, 3.0f, zf + 0.03f, ww, 1.0f, 0.05f, wc);                 // windows
    boxU(cx, 3.0f, zf + 0.03f, ww, 1.0f, 0.05f, wc);
    boxU(w / 2 + 0.03f, 3.0f, 0, 0.05f, 1.0f, d - 3.0f, wc);
    boxU(-w / 2 - 0.03f, 3.0f, 0, 0.05f, 1.0f, d - 3.0f, wc);
    for (int n = 0; n < 3; n++) {                                     // roof vents
        float vx = -w / 3 + n * w / 3;
        box(vx, top + 0.7f, d / 4, 1.6f, 0.7f, 1.6f, C(120, 122, 132));
        box(vx, top + 1.4f, d / 4, 1.8f, 0.1f, 1.8f, C(90, 92, 100));
    }
    portal(j, zf);
}

void tank(float x, float z, float r, float h) {
    sf::Color body = C(205, 215, 225), band = C(130, 150, 170);
    cyl(x, 0, z, r, h, body);
    sphere(x, h, z, r, body, 1, 0.6f, 1, true);
    for (float y = 1.5f; y < h; y += 3.0f) cyl(x, y, z, r + 0.06f, 0.25f, band);
    box(x, 0, z + r + 0.05f, 0.5f, h, 0.08f, C(70, 72, 82));          // ladder
    for (float y = 0.5f; y < h; y += 0.7f) box(x, y, z + r + 0.1f, 0.6f, 0.06f, 0.06f, C(150, 150, 160));
}

void solarPanel(float x, float z, sf::Color pc) {
    cyl(x, 0, z, 0.12f, 1.7f, C(130, 130, 140));
    glPushMatrix();
    glTranslatef(x, 1.8f, z);
    glRotatef(35, 1, 0, 0);
    box(0, -0.04f, 0, 3.2f, 0.08f, 2.6f, pc);
    for (int n = -1; n <= 1; n++) box(n * 1.05f, 0.0f, 0, 0.04f, 0.1f, 2.6f, C(130, 170, 240));
    box(0, 0.0f, -0.43f, 3.2f, 0.1f, 0.04f, C(130, 170, 240));
    box(0, 0.0f, 0.43f, 3.2f, 0.1f, 0.04f, C(130, 170, 240));
    glPopMatrix();
}

// ---------- the five working buildings (drawn in building-local coordinates) ----------
void drawOxygenExt() {
    hall(16, 6, 10, C(188, 192, 200), C(120, 125, 136), OXYGEN);
    tank(-12.5f, -2.0f, 3.2f, 11);
    tank(-12.5f, 4.5f, 2.6f, 8);
    sf::Color pc = C(130, 135, 148);
    tube(-9.3f, 3.4f, -2.0f, -8.0f, 3.4f, -2.0f, 0.3f, pc);
    tube(-9.9f, 3.0f, 4.5f, -8.0f, 3.0f, 4.5f, 0.3f, pc);
    tube(-12.5f, 11.5f, -2.0f, -12.5f, 11.5f, 4.5f, 0.15f, pc);
    box(11.5f, 0, 0, 6, 5, 8, C(175, 180, 190));                      // process module
    box(11.5f, 5, 0, 6.4f, 0.4f, 8.4f, C(110, 115, 126));
    for (int n = 0; n < 3; n++) boxU(11.5f - 1.8f + n * 1.8f, 2.4f, 4.03f, 1.2f, 1.0f, 0.05f, C(110, 200, 235));
    cyl(7, 7.2f, -3, 0.7f, 5.5f, C(150, 150, 162));                   // exhaust stack
    cyl(7, 10.0f, -3, 0.78f, 0.25f, C(220, 90, 60));
    sphereU(7, 12.95f, -3, 0.18f, (sin(gt * 4) > 0) ? C(255, 60, 60) : C(100, 30, 30));
}

void drawWaterExt() {
    hall(16, 5, 10, C(175, 186, 200), C(110, 120, 136), WATER);
    float tx = -12.5f;
    sf::Color leg = C(120, 125, 140);
    for (int a = -1; a <= 1; a += 2)
        for (int b = -1; b <= 1; b += 2) box(tx + a * 1.8f, 0, b * 1.8f, 0.35f, 8.8f, 0.35f, leg);
    tube(tx - 1.8f, 1.0f, -1.8f, tx + 1.8f, 6.0f, -1.8f, 0.08f, leg);
    tube(tx + 1.8f, 1.0f, 1.8f, tx - 1.8f, 6.0f, 1.8f, 0.08f, leg);
    box(tx, 8.8f, 0, 4.8f, 0.3f, 4.8f, leg);
    sphere(tx, 13.2f, 0, 4.3f, C(60, 120, 225));
    cyl(tx, 12.9f, 0, 4.33f, 0.3f, C(40, 85, 180));
    cyl(tx, 0, 0, 0.5f, 8.8f, C(110, 115, 130));
    sf::Color tk = C(165, 178, 195);
    tube(11, 2.4f, -6.5f, 11, 2.4f, -0.8f, 1.8f, tk);                 // horizontal tanks
    sphere(11, 2.4f, -6.5f, 1.8f, tk);
    sphere(11, 2.4f, -0.8f, 1.8f, tk);
    tube(11, 2.4f, 1.0f, 11, 2.4f, 6.7f, 1.8f, tk);
    sphere(11, 2.4f, 1.0f, 1.8f, tk);
    sphere(11, 2.4f, 6.7f, 1.8f, tk);
    box(11, 0, -4, 3.0f, 0.6f, 0.6f, C(90, 92, 102));
    box(11, 0, 4, 3.0f, 0.6f, 0.6f, C(90, 92, 102));
    tube(9.3f, 2.4f, -3.0f, 8.0f, 2.4f, -3.0f, 0.3f, C(120, 130, 150));
    tube(9.3f, 2.4f, 3.0f, 8.0f, 2.4f, 3.0f, 0.3f, C(120, 130, 150));
    sphere(11, 4.4f, -3.5f, 0.25f, C(210, 50, 50));                   // valves
    sphere(11, 4.4f, 3.8f, 0.25f, C(210, 50, 50));
}

void drawPowerExt() {
    hall(16, 6.5f, 10, C(170, 175, 186), C(110, 115, 126), POWER);
    float pulse = 0.5f + 0.5f * sin(gt * 3);
    sphere(0, 7.2f, -1.0f, 3.6f, C(195, 205, 220), 1, 0.75f, 1, true);   // reactor dome
    cylU(0, 7.2f, -1.0f, 3.68f, 0.3f, sf::Color(70, (int)(150 + 80 * pulse), 255, 255));
    for (int s = -1; s <= 1; s += 2)                                  // solar yards left & right
        for (int c2 = 0; c2 < 2; c2++)
            for (int r = 0; r < 3; r++)
                solarPanel(s * (11.5f + c2 * 3.9f), -4.0f + r * 3.6f,
                           running ? C(70, 120, 230) : C(30, 60, 150));
    cyl(0, 0, -9.5f, 0.4f, 17, C(140, 140, 152));                     // pylon
    box(0, 13.5f, -9.5f, 6, 0.25f, 0.25f, C(140, 140, 152));
    box(0, 15.5f, -9.5f, 4.5f, 0.25f, 0.25f, C(140, 140, 152));
    for (int s = -1; s <= 1; s += 2) {
        sphere(s * 3.0f, 13.3f, -9.5f, 0.2f, C(230, 230, 240));
        sphere(s * 2.2f, 15.3f, -9.5f, 0.2f, C(230, 230, 240));
        tube(s * 3.0f, 13.3f, -9.5f, s * 3.0f, 8.0f, -5.2f, 0.05f, C(25, 25, 30));
    }
    sphereU(0, 17.2f, -9.5f, 0.2f, (sin(gt * 4) > 0) ? C(255, 60, 60) : C(100, 30, 30));
    box(-5.5f, 0, -8.5f, 3.0f, 2.0f, 2.0f, C(90, 100, 90));           // transformers
    box(5.5f, 0, -8.5f, 3.0f, 2.0f, 2.0f, C(90, 100, 90));
}

void drawFoodExt() {
    box(0, 0, 0, 18, 0.9f, 11, C(170, 172, 182));                     // base
    bool sick = (evType == 4 && eventAnim > 0);
    for (int r = 0; r < 3; r++) {                                     // crop beds inside the glass
        box(0, 0.9f, -3.0f + r * 3.0f, 14.0f, 0.3f, 1.4f, C(100, 52, 32));
        for (int n = 0; n < 9; n++) {
            float px = -7.0f + n * 1.7f + 0.3f, pz = -3.0f + r * 3.0f;
            float h = 0.5f + 0.5f * (0.5f + 0.5f * sin(gt * 1.5f + n + r));
            cyl(px, 1.2f, pz, 0.05f, h, sick ? C(130, 100, 40) : C(60, 170, 60));
            sphere(px, 1.2f + h, pz, 0.28f, sick ? C(170, 140, 50) : C(110, 220, 100));
        }
    }
    box(0, 0.9f, 6.2f, 4.6f, 3.6f, 2.4f, C(180, 185, 195));           // airlock
    box(0, 4.5f, 6.2f, 5.0f, 0.4f, 2.8f, C(110, 115, 126));
    portal(FOOD, 7.4f);
}
void drawFoodGlass() {                                                // transparent dome (drawn late)
    bldBegin(FOOD);
    dmask(false);
    sphere(0, 0.9f, 0, 5.5f, sf::Color(150, 230, 170, 80), 1.6f, 0.7f, 1.0f, true);
    dmask(true);
    bldEnd();
}

void drawRepairExt() {
    hall(18, 7, 11, C(160, 160, 172), C(100, 100, 118), REPAIR);
    for (int s = -1; s <= 1; s += 2) box(12.0f, 0, 1.0f + s * 3.0f, 0.4f, 9.5f, 0.4f, C(210, 160, 40));  // gantry
    box(12.0f, 9.5f, 1.0f, 0.5f, 0.5f, 7.4f, C(210, 160, 40));
    float hz = 1.0f + 2.5f * sin(gt * 0.6f);
    box(12.0f, 7.8f, hz, 0.8f, 1.2f, 0.8f, C(240, 200, 50));
    tube(12.0f, 9.5f, hz, 12.0f, 9.0f, hz, 0.05f, C(40, 40, 40));
    drawRover(-12.5f, 0, 3.5f, 30, 1.4f);
    for (int n = 0; n < 4; n++) box(-12.0f + (n % 2) * 1.4f, (n / 2) * 1.1f, -3.5f, 1.3f, 1.1f, 1.3f, C(165, 120, 60));
    cyl(-7.5f, 8.2f, -4.5f, 0.07f, 3.5f, C(130, 130, 140));           // antenna
    sphereU(-7.5f, 11.8f, -4.5f, 0.16f, (sin(gt * 4) > 0) ? C(255, 60, 60) : C(100, 30, 30));
    if (sin(gt * 20) > 0.4f) sphereU(12.0f, 0.5f, 6.5f, 0.15f, C(255, 230, 120));    // weld sparks
}

void drawBuildingExt(int j) {
    bldBegin(j);
    shadow(0, 0, 11);
    if (j == OXYGEN) drawOxygenExt();
    else if (j == WATER) drawWaterExt();
    else if (j == POWER) drawPowerExt();
    else if (j == FOOD) drawFoodExt();
    else drawRepairExt();
    if (running) {                                                   // glow on the ground while working
        lit(false);
        dmask(false);
        disc(0, 0.09f, 0, 12.5f, sf::Color(255, 230, 120, (int)(30 + 22 * sin(gt * 12))));
        dmask(true);
        lit(true);
    }
    bldEnd();
}

// ======================================================================
//  CITY: terrain, plaza, roads, habitats ...
// ======================================================================
void road(float x0, float z0, float x1, float z1, float w) {
    float dx = x1 - x0, dz = z1 - z0, L = sqrt(dx * dx + dz * dz);
    float h = atan2(dx, dz) * 180.0f / PI_F;
    glPushMatrix();
    glTranslatef(x0, 0, z0);
    glRotatef(h, 0, 1, 0);
    box(0, 0.03f, L / 2, w, 0.04f, L, C(78, 64, 64));
    box(-w / 2, 0.04f, L / 2, 0.25f, 0.04f, L, C(200, 170, 90));
    box(w / 2, 0.04f, L / 2, 0.25f, 0.04f, L, C(200, 170, 90));
    for (float t = 1; t < L - 1; t += 4) box(0, 0.08f, t, 0.2f, 0.02f, 1.6f, C(225, 225, 225));
    for (float t = 4; t < L; t += 12)                                // street lamps
        for (int s = -1; s <= 1; s += 2) {
            float lx = s * (w / 2 + 0.8f);
            cyl(lx, 0, t, 0.08f, 4.2f, C(120, 120, 130));
            sphereU(lx, 4.35f, t, 0.28f, C(255, 235, 170));
        }
    glPopMatrix();
}

void habitat(float x, float z, int variant) {
    float rot = atan2(-x, -z) * 180.0f / PI_F;
    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(rot, 0, 1, 0);
    shadow(0, 0, 7);
    box(0, 0, 0, 10, 0.5f, 7, C(100, 100, 110));
    box(0, 0.5f, 0, 9.6f, 3.8f, 6.6f, C(192, 194, 204));
    box(0, 4.3f, 0, 10.2f, 0.4f, 7.2f, C(120, 122, 134));
    for (int n = 0; n < 4; n++) boxU(-3.6f + n * 2.4f, 2.3f, 3.32f, 1.4f, 1.0f, 0.05f, C(255, 225, 150));
    box(0, 0.5f, 3.32f, 1.8f, 2.2f, 0.1f, C(60, 62, 72));
    if (variant % 2 == 0) {
        sphere(0, 4.7f, 0, 3.0f, C(205, 210, 220), 1, 0.7f, 1, true);
    } else {
        box(0, 4.7f, 0, 6, 2.2f, 4, C(185, 188, 198));
        box(0, 6.9f, 0, 6.4f, 0.3f, 4.4f, C(120, 122, 134));
        for (int n = 0; n < 3; n++) boxU(-2.0f + n * 2.0f, 5.5f, 2.02f, 1.2f, 0.8f, 0.05f, C(255, 225, 150));
    }
    tube(5, 1.5f, 0, 9, 1.5f, 0, 0.9f, C(170, 172, 182));            // corridor stub
    cyl(-4, 4.7f, -2, 0.06f, 3.0f, C(140, 140, 150));
    sphereU(-4, 7.8f, -2, 0.12f, (sin(gt * 4 + x) > 0) ? C(255, 60, 60) : C(100, 30, 30));
    glPopMatrix();
}

void domeHab(float x, float z, float r) {
    shadow(x, z, r + 1);
    cyl(x, 0, z, r + 0.4f, 0.6f, C(120, 120, 130));
    sphere(x, 0.6f, z, r, C(205, 210, 222), 1, 0.85f, 1, true);
    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(atan2(-x, -z) * 180.0f / PI_F, 0, 1, 0);
    box(0, 0, r - 0.4f, 2.4f, 2.4f, 1.6f, C(170, 172, 182));
    boxU(0, 0.2f, r + 0.42f, 1.5f, 1.9f, 0.05f, C(70, 140, 115));
    glPopMatrix();
}

void commTower(float x, float z, float h) {
    sf::Color m = C(190, 190, 200);
    for (int a = -1; a <= 1; a += 2)
        for (int b = -1; b <= 1; b += 2) tube(x + a * 1.4f, 0, z + b * 1.4f, x + a * 0.35f, h, z + b * 0.35f, 0.12f, m);
    for (float y = 3; y < h; y += 4) {
        float s = 1.4f - 1.05f * (y / h);
        box(x, y, z, s * 2, 0.15f, s * 2, C(150, 150, 160));
    }
    cyl(x, 0, z, 0.3f, h + 3, m);
    sphere(x + 0.6f, h - 2, z, 1.2f, C(225, 225, 232), 0.5f, 1, 1, true);        // dish
    sphereU(x, h + 3.2f, z, 0.2f, (sin(gt * 4 + h) > 0) ? C(255, 60, 60) : C(100, 30, 30));
}
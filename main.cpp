#include <Windows.h>
#include <windowsx.h>
#include <gl/GL.h>
#include <gl/glu.h>
#include <math.h>
#include <cmath>

#pragma comment (lib, "OpenGL32.lib")
#pragma comment(lib, "glu32.lib")

#define WINDOW_TITLE "OpenGL Window"

// ================= Global Variable State =================
float y = 0.0f;
enum PartID {
	RIGHT_LEG,
	LEFT_LEG,
	RIGHT_ARM,
	LEFT_ARM,
	RIGHT_FOREARM,
	LEFT_FOREARM,
	RIGHT_HAND,
	LEFT_HAND,
	RIGHT_FINGERS,
	LEFT_FINGERS,
	PART_COUNT
};

int g_selectedPart = -1;

// ----- Leg -----
float RLegAngleX = 0.0f, RLegAngleZ = 0.0f;
float RKneeAngleX = 0.0f, RKneeAngleZ = 0.0f;
float LLegAngleX = 0.0f, LLegAngleZ = 0.0f;
float LKneeAngleX = 0.0f, LKneeAngleZ = 0.0f;

// Whole arm rotation
float RArmAngleY = 0.0f, RArmAngleZ = 0.0f;
float LArmAngleY = 0.0f, LArmAngleZ = 0.0f;

// Forearm rotation
float RForearmAngleY = 0.0f, RForearmAngleZ = 0.0f;
float LForearmAngleY = 0.0f, LForearmAngleZ = 0.0f;

// Hand Rotation
float RHandAngleX = 0.0f, RHandAngleZ = 0.0f;
float LHandAngleX = 0.0f, LHandAngleZ = 0.0f;

//Finger Rotation
// Thumb
float RThumbBaseAngle = 0.0f, RThumbTipAngle = 0.0f;
float LThumbBaseAngle = 0.0f, LThumbTipAngle = 0.0f;
// ShiZhi
float RShiZhiBaseAngle = 0.0f, RShiZhiMiddleAngle = 0.0f, RShiZhiTipAngle = 0.0f;
float LShiZhiBaseAngle = 0.0f, LShiZhiMiddleAngle = 0.0f, LShiZhiTipAngle = 0.0f;
// ZhonZhi
float RZhongZhiBaseAngle = 0.0f, RZhongZhiMiddleAngle = 0.0f, RZhongZhiTipAngle = 0.0f;
float LZhongZhiBaseAngle = 0.0f, LZhongZhiMiddleAngle = 0.0f, LZhongZhiTipAngle = 0.0f;
// WuMingZhi
float RWuMingZhiBaseAngle = 0.0f, RWuMingZhiTipAngle = 0.0f;
float LWuMingZhiBaseAngle = 0.0f, LWuMingZhiTipAngle = 0.0f;
// XiaoZhi
float RXiaoZhiBaseAngle = 0.0f, RXiaoZhiTipAngle = 0.0f;
float LXiaoZhiBaseAngle = 0.0f, LXiaoZhiTipAngle = 0.0f;

// Texture
GLuint textures[9];
const char* textureFiles[] = { "pupil.bmp", "cloud.bmp", "weapon.bmp", "armor1.bmp", "armor2.bmp", "armor3.bmp","armor4.bmp", "armor5.bmp", "armor6.bmp" };
const int textureCount = sizeof(textureFiles) / sizeof(textureFiles[0]);
int currentTexIndex = 3;
const int NUM_TEXTURES = 9;

// Projection toggle
bool usePerspective = true;
int windowWidth = 800;
int windowHeight = 600;

// Camera rotation angles
float cameraRotX = 0.0f;
float cameraRotY = 0.0f;

// Mouse tracking
int lastMouseX = 0;
int lastMouseY = 0;
bool isDragging = false;
float cameraZoom = -2.5f;

// Light
float lightAngle = 0.0f;
float lightRadius = 1.0f;  // distance of light from the model

// Weapon
float weaponScale = 1.0f;

// Animation Global Variables
// walk
bool isWalking = false;
float walkTime = 0.0f;
float walkSpeed = 2.0f;
// run
bool isRunning = false;
float runTime = 0.0f;
float runSpeed = 6.0f;
// jump
bool isJumping = false;
float jumpTime = 0.0f;
float jumpDuration = 10.0f;
float jumpHeight = 0.5f;
float jumpSpeed = 3.5f;
float jumpOffsetY = 0.0f;
// fly
bool isFlying = false;
float flyTime = 0.0f;
float cloudX = -3.0f;
float cloudY = -0.9f;
float flyRotation = 0.0f;
float cloudTargetX = 0.0f;
float cloudStartX = -3.0f;
float flyForward = 0.0f;
float flyRotate = 0.0f;
float orbitRadius = 0.6f;

// weapon attack
bool isWeaponAttacking = false;
float attackTime = 0.0f;
bool isWeaponSpinning = false;
float spinSpeed = 10.0f;


//Flip animation
bool  isFlipping = false;
float flipTime = 0.0f;
float flipDuration = 1.2f;     // total seconds
float flipRotX = 0.0f;     // applied in display()
float flipHeight = 1.0f;     // jump apex

// --- Manual Page State ---
bool showManual = false;
int manualPage = 0;
const int totalPages = 2;
GLuint fontBase;

void resetToTPose() {
	y = 0.0f;
	weaponScale = 1.0f;

	// Legs & Knees
	RLegAngleX = RLegAngleZ = LLegAngleX = LLegAngleZ = 0.0f;
	RKneeAngleX = RKneeAngleZ = LKneeAngleX = LKneeAngleZ = 0.0f;

	// Arms & Forearms
	RArmAngleY = RArmAngleZ = 0.0f;
	LArmAngleY = LArmAngleZ = 0.0f;
	RForearmAngleY = RForearmAngleZ = 0.0f;
	LForearmAngleY = LForearmAngleZ = 0.0f;

	// Hands
	RHandAngleX = RHandAngleZ = 0.0f;
	LHandAngleX = LHandAngleZ = 0.0f;

	// Fingers
	RThumbBaseAngle = RThumbTipAngle = LThumbBaseAngle = LThumbTipAngle = 0;
	RShiZhiBaseAngle = RShiZhiMiddleAngle = RShiZhiTipAngle = 0.0f;
	LShiZhiBaseAngle = LShiZhiMiddleAngle = LShiZhiTipAngle = 0.0f;
	RZhongZhiBaseAngle = RZhongZhiMiddleAngle = RZhongZhiTipAngle = 0.0f;
	LZhongZhiBaseAngle = LZhongZhiMiddleAngle = LZhongZhiTipAngle = 0.0f;
	RWuMingZhiBaseAngle = RWuMingZhiTipAngle = LWuMingZhiBaseAngle = LWuMingZhiTipAngle = 0.0f;
	RXiaoZhiBaseAngle = RXiaoZhiTipAngle = LXiaoZhiBaseAngle = LXiaoZhiTipAngle = 0.0f;

	// Cloud & offsets
	cloudX = -3;
	jumpOffsetY = 0.0f;
}

// Setup camera transform (position + rotation)
void setupCamera()
{
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glTranslatef(0.0f, 0.0f, cameraZoom);   // zoom in/out
	glRotatef(cameraRotX, 1.0f, 0.0f, 0.0f);  // pitch
	glRotatef(cameraRotY, 0.0f, 1.0f, 0.0f);  // yaw
}

void setupProjection(int w, int h) {
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	float aspect = (float)w / (float)h;
	if (usePerspective) {
		// Perspective projection
		gluPerspective(60.0, aspect, 0.1, 100.0);
	}
	else {
		// Orthographic projection
		if (w <= h)
			glOrtho(-2.0, 2.0, -2.0 * h / w, 2.0 * h / w, -10.0, 10.0);
		else
			glOrtho(-2.0 * w / h, 2.0 * w / h, -2.0, 2.0, -10.0, 10.0);
	}

	glMatrixMode(GL_MODELVIEW);
}

void reshape(int w, int h) {
	windowWidth = w;
	windowHeight = h;

	glViewport(0, 0, w, h);
	setupProjection(w, h);
}

// Setup light source and draw sphere
void setupLight()
{
	// Convert angle to radians
	float rad = lightAngle * 3.14159f / 180.0f;

	float lightX = cos(rad) * lightRadius;  // orbit in XZ plane
	float lightY = 1.5f;
	float lightZ = sin(rad) * lightRadius;

	GLfloat lightPos[] = { lightX, lightY, lightZ, 1.0f };
	glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

	// Draw light indicator sphere
	glPushMatrix();
	glTranslatef(lightX, lightY, lightZ);
	glDisable(GL_LIGHTING);
	glColor3f(1.0f, 1.0f, 0.0f);
	GLUquadric* quad = gluNewQuadric();
	gluSphere(quad, 0.05, 16, 16);
	gluDeleteQuadric(quad);
	glEnable(GL_LIGHTING);
	glPopMatrix();
}

LRESULT WINAPI WindowProcedure(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	case WM_LBUTTONDOWN:  // Left mouse button pressed
		isDragging = true;
		lastMouseX = GET_X_LPARAM(lParam);
		lastMouseY = GET_Y_LPARAM(lParam);
		break;

	case WM_LBUTTONUP:  // Left mouse button released
		isDragging = false;
		break;

	case WM_MOUSEMOVE:
		if (isDragging) {
			int mouseX = GET_X_LPARAM(lParam);
			int mouseY = GET_Y_LPARAM(lParam);

			int dx = mouseX - lastMouseX;
			int dy = mouseY - lastMouseY;

			cameraRotY += dx * 0.5f;   // rotate left/right
			cameraRotX += dy * 0.5f;   // rotate up/down

			lastMouseX = mouseX;
			lastMouseY = mouseY;

			InvalidateRect(hWnd, NULL, FALSE);
		}
		break;

	case WM_MOUSEWHEEL:
	{
		int delta = GET_WHEEL_DELTA_WPARAM(wParam);
		if (delta > 0) {
			cameraZoom += 0.2f;   // zoom in
		}
		else if (delta < 0) {
			cameraZoom -= 0.2f;   // zoom out
		}
		InvalidateRect(hWnd, NULL, FALSE);
	}
	break;

	case WM_KEYDOWN:
	{
		// --- detect modifiers ---
		bool shiftDown = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
		bool ctrlDown = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
		bool altDown = (GetKeyState(VK_MENU) & 0x8000) != 0; // Alt key

		switch (wParam) {

		case VK_OEM_COMMA:
			y -= 2.0f;
			break;
		case VK_OEM_PERIOD:
			y += 2.0f;
			break;

		case '1': g_selectedPart = RIGHT_LEG; break;
		case '2': g_selectedPart = LEFT_LEG;  break;
		case '3': g_selectedPart = RIGHT_ARM; break;
		case '4': g_selectedPart = LEFT_ARM;  break;
		case '5': g_selectedPart = RIGHT_FOREARM; break;
		case '6': g_selectedPart = LEFT_FOREARM;  break;
		case '7': g_selectedPart = RIGHT_HAND; break;
		case '8': g_selectedPart = LEFT_HAND;  break;
		case '9': g_selectedPart = RIGHT_FINGERS;  break;
		case '0': g_selectedPart = LEFT_FINGERS;  break;

		case VK_SPACE:
			// Reset pose
			resetToTPose();

			// Reset all animation flags
			isWalking = false;
			isRunning = false;
			isJumping = false;
			isFlying = false;
			isWeaponAttacking = false;
			isWeaponSpinning = false;

			// Reset all timers
			walkTime = 0.0f;
			runTime = 0.0f;
			jumpTime = 0.0f;
			flyTime = 0.0f;
			attackTime = 0.0f;
			flyRotate = 0.0f;
			flyForward = 0.0f;

			// Reset camera & light
			lastMouseX = 0;
			lastMouseY = 0;
			cameraZoom = -2.5f;
			cameraRotX = 0.0f;
			cameraRotY = 0.0f;
			lightAngle = 0.0f;

			usePerspective = true;
			setupProjection(windowWidth, windowHeight);

			InvalidateRect(hWnd, NULL, FALSE); // redraw
			break;

		case VK_LEFT:
			if (g_selectedPart == RIGHT_LEG) {
				if (shiftDown) RLegAngleZ = fmaxf(RLegAngleZ - 2.0, -50.0);
				if (ctrlDown) RKneeAngleZ = fmaxf(RKneeAngleZ - 2.0, -90.0);
			}
			if (g_selectedPart == LEFT_LEG) {
				if (shiftDown) LLegAngleZ = fmaxf(LLegAngleZ - 2.0, -90.0);
				if (ctrlDown) LKneeAngleZ = fmaxf(LKneeAngleZ - 2.0, 0.0);
			}
			break;

		case VK_RIGHT:
			if (g_selectedPart == RIGHT_LEG) {
				if (shiftDown) RLegAngleZ = fminf(RLegAngleZ + 2.0, 90.0);
				if (ctrlDown) RKneeAngleZ = fminf(RKneeAngleZ + 2.0, 0.0);
			}
			if (g_selectedPart == LEFT_LEG) {
				if (shiftDown) LLegAngleZ = fminf(LLegAngleZ + 2.0, 50.0);
				if (ctrlDown) LKneeAngleZ = fminf(LKneeAngleZ + 2.0, 90.0);
			}
			break;

		case VK_UP:
			if (g_selectedPart == RIGHT_LEG) {
				if (shiftDown)       RLegAngleX = fmaxf(RLegAngleX - 2.0f, -90.0f);
				else if (ctrlDown)   RKneeAngleX = fmaxf(RKneeAngleX - 2.0f, 0.0f);
			}
			else if (g_selectedPart == LEFT_LEG) {
				if (shiftDown)       LLegAngleX = fmaxf(LLegAngleX - 2.0f, -90.0f);
				else if (ctrlDown)   LKneeAngleX = fmaxf(LKneeAngleX - 2.0f, 0.0f);
			}
			else  if (g_selectedPart == RIGHT_ARM) {
				if (shiftDown)   RArmAngleY = fmaxf(RArmAngleY - 2.0f, -90.0f);  // forward
				else if (ctrlDown) RArmAngleZ = fminf(RArmAngleZ + 2.0f, 60.0f);  // side down
			}
			else if (g_selectedPart == LEFT_ARM) {
				if (shiftDown)   LArmAngleY = fminf(LArmAngleY + 2.0f, 90.0f);
				else if (ctrlDown) LArmAngleZ = fmaxf(LArmAngleZ - 2.0f, -60.0f);
			}
			else if (g_selectedPart == RIGHT_FOREARM) {
				if (shiftDown)   RForearmAngleY = fmaxf(RForearmAngleY - 2.0f, -135.0f);      // straighten
				else if (ctrlDown) RForearmAngleZ = fminf(RForearmAngleZ + 2.0f, 120.0f); // twist inward
			}
			else if (g_selectedPart == LEFT_FOREARM) {
				if (shiftDown)   LForearmAngleY = fminf(LForearmAngleY + 2.0f, 135.0f);
				else if (ctrlDown) LForearmAngleZ = fmaxf(LForearmAngleZ - 2.0f, -120.0f);
			}
			else if (g_selectedPart == RIGHT_HAND) {
				if (shiftDown)         RHandAngleX = fminf(RHandAngleX + 2.0f, 180.0f);   // bend forward 
				else if (ctrlDown)     RHandAngleZ = fminf(RHandAngleZ + 2.0f, 75.0f);  // tilt sideways
			}
			else if (g_selectedPart == LEFT_HAND) {
				if (shiftDown)         LHandAngleX = fminf(LHandAngleX + 2.0f, 180.0f);   // bend forward 
				else if (ctrlDown)     LHandAngleZ = fminf(LHandAngleZ + 2.0f, 75.0f);  // tilt sideways
			}
			else if (g_selectedPart == RIGHT_FINGERS) {
				if (shiftDown) {
					RThumbBaseAngle = fminf(RThumbBaseAngle + 2.0f, 25);
					RThumbTipAngle = fminf(RThumbTipAngle + 2.0f, 30);
					RShiZhiBaseAngle = fminf(RShiZhiBaseAngle + 2.0f, 15);
					RShiZhiMiddleAngle = fminf(RShiZhiMiddleAngle + 2.0f, 25);
					RShiZhiTipAngle = fminf(RShiZhiTipAngle + 2.0f, 7);
					RZhongZhiBaseAngle = fminf(RZhongZhiBaseAngle + 2.0f, 15);
					RZhongZhiMiddleAngle = fminf(RZhongZhiMiddleAngle + 2.0f, 25);
					RZhongZhiTipAngle = fminf(RZhongZhiTipAngle + 2.0f, 7);
					RWuMingZhiBaseAngle = fminf(RWuMingZhiBaseAngle + 2.0f, 25);
					RWuMingZhiTipAngle = fminf(RWuMingZhiTipAngle + 2.0f, 30);
					RXiaoZhiBaseAngle = fminf(RXiaoZhiBaseAngle + 2.0f, 10);
					RXiaoZhiTipAngle = fminf(RXiaoZhiTipAngle + 2.0f, 7);
				}
			}
			else if (g_selectedPart == LEFT_FINGERS) {
				if (shiftDown) {
					LThumbBaseAngle = fmaxf(LThumbBaseAngle - 2.0f, -25);
					LThumbTipAngle = fmaxf(LThumbTipAngle - 2.0f, -30);
					LShiZhiBaseAngle = fmaxf(LShiZhiBaseAngle - 2.0f, -15);
					LShiZhiMiddleAngle = fmaxf(LShiZhiMiddleAngle - 2.0f, -25);
					LShiZhiTipAngle = fmaxf(LShiZhiTipAngle - 2.0f, -7);
					LZhongZhiBaseAngle = fmaxf(LZhongZhiBaseAngle - 2.0f, -15);
					LZhongZhiMiddleAngle = fmaxf(LZhongZhiMiddleAngle - 2.0f, -25);
					LZhongZhiTipAngle = fmaxf(LZhongZhiTipAngle - 2.0f, -7);
					LWuMingZhiBaseAngle = fmaxf(LWuMingZhiBaseAngle - 2.0f, -25);
					LWuMingZhiTipAngle = fmaxf(LWuMingZhiTipAngle - 2.0f, -30);
					LXiaoZhiBaseAngle = fmaxf(LXiaoZhiBaseAngle - 2.0f, -10);
					LXiaoZhiTipAngle = fmaxf(LXiaoZhiTipAngle - 2.0f, -7);
				}
			}
			break;

		case VK_DOWN:
			if (g_selectedPart == RIGHT_LEG) {
				if (shiftDown)       RLegAngleX = fminf(RLegAngleX + 2.0f, 60.0f);
				else if (ctrlDown)   RKneeAngleX = fminf(RKneeAngleX + 2.0f, 90.0f);
			}
			else if (g_selectedPart == LEFT_LEG) {
				if (shiftDown)       LLegAngleX = fminf(LLegAngleX + 2.0f, 60.0f);
				else if (ctrlDown)   LKneeAngleX = fminf(LKneeAngleX + 2.0f, 90.0f);
			}
			else  if (g_selectedPart == RIGHT_ARM) {
				if (shiftDown)   RArmAngleY = fminf(RArmAngleY + 2.0f, 0.0f);   // backward
				else if (ctrlDown) RArmAngleZ = fmaxf(RArmAngleZ - 2.0f, -70.0f); // side up
			}
			else if (g_selectedPart == LEFT_ARM) {
				if (shiftDown)   LArmAngleY = fmaxf(LArmAngleY - 2.0f, 0.0f);
				else if (ctrlDown) LArmAngleZ = fminf(LArmAngleZ + 2.0f, 70.0f);
			}
			else if (g_selectedPart == RIGHT_FOREARM) {
				if (shiftDown)   RForearmAngleY = fminf(RForearmAngleY + 2.0f, 0.0f);    // bend
				else if (ctrlDown) RForearmAngleZ = fmaxf(RForearmAngleZ - 2.0f, -120.0f);   // twist outward
			}
			else if (g_selectedPart == LEFT_FOREARM) {
				if (shiftDown)   LForearmAngleY = fmaxf(LForearmAngleY - 2.0f, 0.0f);
				else if (ctrlDown) LForearmAngleZ = fminf(LForearmAngleZ + 2.0f, 120.0f);
			}
			else if (g_selectedPart == RIGHT_HAND) {
				if (shiftDown)        RHandAngleX = fmaxf(RHandAngleX - 2.0f, -180.0f);  // bend backward
				else if (ctrlDown)     RHandAngleZ = fmaxf(RHandAngleZ - 2.0f, -65.0f); // tilt back
			}
			else if (g_selectedPart == LEFT_HAND) {
				if (shiftDown)        LHandAngleX = fmaxf(LHandAngleX - 2.0f, -180.0f);  // bend backward
				else if (ctrlDown)     LHandAngleZ = fmaxf(LHandAngleZ - 2.0f, -65.0f); // tilt back
			}
			else if (g_selectedPart == RIGHT_FINGERS) {
				if (shiftDown) {
					RThumbBaseAngle = fmaxf(RThumbBaseAngle - 2.0f, 0);
					RThumbTipAngle = fmaxf(RThumbTipAngle - 2.0f, 0);
					RShiZhiBaseAngle = fmaxf(RShiZhiBaseAngle - 2.0f, 0);
					RShiZhiMiddleAngle = fmaxf(RShiZhiMiddleAngle - 2.0f, 0);
					RShiZhiTipAngle = fmaxf(RShiZhiTipAngle - 1.0f, 0);
					RZhongZhiBaseAngle = fmaxf(RZhongZhiBaseAngle - 2.0f, 0);
					RZhongZhiMiddleAngle = fmaxf(RZhongZhiMiddleAngle - 2.0f, 0);
					RZhongZhiTipAngle = fmaxf(RZhongZhiTipAngle - 2.0f, 0);
					RWuMingZhiBaseAngle = fmaxf(RWuMingZhiBaseAngle - 2.0f, 0);
					RWuMingZhiTipAngle = fmaxf(RWuMingZhiTipAngle - 2.0f, 0);
					RXiaoZhiBaseAngle = fmaxf(RXiaoZhiBaseAngle - 2.0f, 0);
					RXiaoZhiTipAngle = fmaxf(RXiaoZhiTipAngle - 2.0f, 0);
				}
			}
			else if (g_selectedPart == LEFT_FINGERS) {
				if (shiftDown) {
					LThumbBaseAngle = fminf(LThumbBaseAngle + 2.0f, 0);
					LThumbTipAngle = fminf(LThumbTipAngle + 2.0f, 0);
					LShiZhiBaseAngle = fminf(LShiZhiBaseAngle + 2.0f, 0);
					LShiZhiMiddleAngle = fminf(LShiZhiMiddleAngle + 2.0f, 0);
					LShiZhiTipAngle = fminf(LShiZhiTipAngle + 2.0f, 0);
					LZhongZhiBaseAngle = fminf(LZhongZhiBaseAngle + 2.0f, 0);
					LZhongZhiMiddleAngle = fminf(LZhongZhiMiddleAngle + 2.0f, 0);
					LZhongZhiTipAngle = fminf(LZhongZhiTipAngle + 2.0f, 0);
					LWuMingZhiBaseAngle = fminf(LWuMingZhiBaseAngle + 2.0f, 0);
					LWuMingZhiTipAngle = fminf(LWuMingZhiTipAngle + 2.0f, 0);
					LXiaoZhiBaseAngle = fminf(LXiaoZhiBaseAngle + 2.0f, 0);
					LXiaoZhiTipAngle = fminf(LXiaoZhiTipAngle + 2.0f, 0);
				}
			}
			break;

			// Change Texture
		case VK_OEM_PLUS:   // '=' key
		case VK_ADD:        // numpad '+'
			currentTexIndex++;
			if (currentTexIndex > NUM_TEXTURES - 1) currentTexIndex = 3;
			break;
		case VK_OEM_MINUS:  // '-' key
		case VK_SUBTRACT:   // numpad '-'
			currentTexIndex--;
			if (currentTexIndex < 3) currentTexIndex = NUM_TEXTURES - 1;
			break;

			// Rotate Light
		case VK_OEM_4:
			lightAngle += 1.0f;
			if (lightAngle >= 360.0f) lightAngle = 0.0f;
			break;
		case VK_OEM_6:
			lightAngle -= 1.0f;
			if (lightAngle <= 0.0f) lightAngle = 360.0f;
			break;

		case 'W': // walk
			isWalking = !isWalking;
			if (!isWalking) resetToTPose();
			break;

		case 'Q': // run
			isRunning = !isRunning;
			if (!isRunning) resetToTPose();
			break;

		case 'E': // jump
			if (isJumping) {
				// second press ? stop and reset
				isJumping = false;
				resetToTPose();
			}
			else {
				isJumping = true;
				jumpTime = 0.0f;
			}
			break;

		case 'R': // fly
			if (isFlying) {
				// second press ? stop and reset
				isFlying = false;
				resetToTPose();
				flyTime = 0.0f;
				flyRotate = 0.0f;
				flyForward = 0.0f;
			}
			else {
				isFlying = true;
				flyTime = 0.0f;
				cloudX = -3.0f;   // reset cloud start
				flyRotate = 0.0f;
			}
			break;

		case 'T': // attack
			if (!isWeaponAttacking) {
				isWeaponAttacking = true;
				attackTime = 0.0f;
			}
			break;

		case 'Y': // spin
			if (isWeaponSpinning) {
				isWeaponSpinning = false;
				resetToTPose();
			}
			else {
				isWeaponSpinning = true;
			}
			break;

		case 'A':
			if (isWeaponSpinning) {
				LArmAngleZ = fmaxf(LArmAngleZ - 2.0f, -35.0f);
			}
			break;

		case 'S':
			if (isWeaponSpinning) {
				LArmAngleZ = fminf(LArmAngleZ + 2.0f, 15.0f);
			}
			break;

		case 'D':
			if (isWeaponSpinning) {
				LArmAngleY = fminf(LArmAngleY + 2.0f, 60.0f);
			}
			break;

		case 'F':
			if (isWeaponSpinning) {
				LArmAngleY = fmaxf(LArmAngleY - 2.0f, -60.0f);
			}
			break;

		case 'Z':
			weaponScale = fminf(weaponScale + 0.1f, 1.3f);
			break;

		case 'X':
			weaponScale = fmaxf(weaponScale - 0.1f, 0.7f);
			break;

		case 'H':
			showManual = !showManual;
			manualPage = 0;  // reset to first page
			InvalidateRect(hWnd, NULL, FALSE);
			break;

		case 'N':   // Next page
			if (showManual && manualPage < totalPages - 1) {
				manualPage++;
				InvalidateRect(hWnd, NULL, FALSE);
			}
			break;

		case 'B':   // Previous page
			if (showManual && manualPage > 0) {
				manualPage--;
				InvalidateRect(hWnd, NULL, FALSE);
			}
			break;

		case 'P': // toggle projection
			usePerspective = !usePerspective;
			setupProjection(windowWidth, windowHeight);
			InvalidateRect(hWnd, NULL, FALSE); // redraw window
			break;

		case 'C': // flip
			if (!isFlipping) {
				// cancel other mutually exclusive motions
				isWalking = isRunning = isJumping = isFlying = false;
				isWeaponAttacking = false;

				flipTime = 0.0f;
				flipRotX = 0.0f;
				jumpOffsetY = 0.0f;
				isFlipping = true;
			}
			else {
				// press again to cancel early
				isFlipping = false;
				flipTime = 0.0f;
				flipRotX = 0.0f;
				jumpOffsetY = 0.0f;
				resetToTPose();
			}
			break;

		}
	}
	break;


	default:
		return DefWindowProc(hWnd, msg, wParam, lParam);
	}

	return 0;
}
//--------------------------------------------------------------------

bool initPixelFormat(HDC hdc)
{
	PIXELFORMATDESCRIPTOR pfd;
	ZeroMemory(&pfd, sizeof(PIXELFORMATDESCRIPTOR));

	pfd.cAlphaBits = 8;
	pfd.cColorBits = 32;
	pfd.cDepthBits = 24;
	pfd.cStencilBits = 0;

	pfd.dwFlags = PFD_DOUBLEBUFFER | PFD_SUPPORT_OPENGL | PFD_DRAW_TO_WINDOW;

	pfd.iLayerType = PFD_MAIN_PLANE;
	pfd.iPixelType = PFD_TYPE_RGBA;
	pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	pfd.nVersion = 1;

	// choose pixel format returns the number most similar pixel format available
	int n = ChoosePixelFormat(hdc, &pfd);

	// set pixel format returns whether it sucessfully set the pixel format
	if (SetPixelFormat(hdc, n, &pfd))
	{
		return true;
	}
	else
	{
		return false;
	}
}
//--------------------------------------------------------------------

void loadTextures()
{
	glGenTextures(textureCount, textures);

	for (int i = 0; i < textureCount; ++i)
	{
		HBITMAP hBMP = (HBITMAP)LoadImage(GetModuleHandle(NULL), textureFiles[i], IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION | LR_LOADFROMFILE);
		if (!hBMP)
		{
			MessageBox(NULL, "Failed to load texture image.", "Error", MB_OK | MB_ICONERROR);
			continue;
		}

		BITMAP bmp;
		GetObject(hBMP, sizeof(BITMAP), &bmp);

		glBindTexture(GL_TEXTURE_2D, textures[i]);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, bmp.bmWidth, bmp.bmHeight, 0, GL_BGR_EXT, GL_UNSIGNED_BYTE, bmp.bmBits);

		DeleteObject(hBMP);
	}
}

// weapon
void weapon()
{
	glColor3f(1.0f, 1.0f, 1.0f);
	glPushMatrix();
	glTranslatef(-.21, -.01, .32);
	glRotatef(-90, 1, 0, 0);
	glPushMatrix();
	glScalef(1.0f, weaponScale, 1.0f);
	glTranslatef(.8f, .0f, .0f);

	// --- Texture setup ---
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[2]);
	GLUquadric* quad = gluNewQuadric();
	gluQuadricDrawStyle(quad, GLU_FILL);
	gluQuadricNormals(quad, GLU_SMOOTH);
	gluQuadricTexture(quad, GL_TRUE);

	// --- main stick ---
	glPushMatrix();
	glRotatef(-90, 1, 0, 0);
	gluCylinder(quad, 0.035, 0.035, 0.6, 20, 20);

	// Base cap
	glPushMatrix();
	glRotatef(180, 1, 0, 0);
	gluDisk(quad, 0.0, 0.035, 20, 1);
	glPopMatrix();

	// Top cap
	glPushMatrix();
	glTranslatef(0.0f, 0.0f, 0.6f);
	gluDisk(quad, 0.0, 0.035, 20, 1);
	glPopMatrix();
	glPopMatrix();

	// --- lower side stick ---
	glPushMatrix();
	glRotatef(-90, 1, 0, 0);
	glTranslatef(0.0f, 0.0f, -.2f);
	gluCylinder(quad, 0.05, 0.05, 0.3, 20, 20);

	// Base cap
	glPushMatrix();
	glRotatef(180, 1, 0, 0);
	gluDisk(quad, 0.0, 0.05, 20, 1);
	glPopMatrix();

	// Top cap
	glPushMatrix();
	glTranslatef(0.0f, 0.0f, 0.3f);
	gluDisk(quad, 0.0, 0.05, 20, 1);
	glPopMatrix();
	glPopMatrix();

	// --- upper side stick ---
	glPushMatrix();
	glRotatef(-90, 1, 0, 0);
	glTranslatef(0.0f, 0.0f, .6f);
	gluCylinder(quad, 0.05, 0.05, 0.3, 20, 20);

	// Base cap
	glPushMatrix();
	glRotatef(180, 1, 0, 0);
	gluDisk(quad, 0.0, 0.05, 20, 1);
	glPopMatrix();

	// Top cap
	glPushMatrix();
	glTranslatef(0.0f, 0.0f, 0.3f);
	gluDisk(quad, 0.0, 0.05, 20, 1);
	glPopMatrix();
	glPopMatrix();

	// --- cleanup ---
	glDisable(GL_TEXTURE_2D);
	gluDeleteQuadric(quad);
	glPopMatrix();
	glPopMatrix();
}

static inline float clamp01(float v) { return v < 0 ? 0 : (v > 1 ? 1 : v); }

// ================= Upper Arm Parameters and Draw Upper Arm =================
static const int ARM_STACKS = 5;
static const int ARM_SLICES = 16;
static const float ARM_LENGTH = 0.20f;
static const float ARM_BACK_FLATNESS = 0.1f;

static float g_armRadiiY[ARM_STACKS + 1] = {
	0.10f,  // shoulder
	0.095f, // just below shoulder
	0.095f, // mid upper arm
	0.085f, // lower upper arm
	0.075f, // forearm
	0.065f  // wrist
};
static float g_armRadiiZ[ARM_STACKS + 1] = {
	0.09f,
	0.085f,
	0.085f,
	0.075f,
	0.065f,
	0.055f
};

void drawUpperArm()
{
	const float halfL = ARM_LENGTH * 0.5f;
	const float stepX = ARM_LENGTH / ARM_STACKS;
	const float dtheta = 2.0f * 3.14159f / ARM_SLICES;

	// sides
	for (int i = 0; i < ARM_STACKS; ++i)
	{
		float x0 = -halfL + i * stepX;
		float x1 = x0 + stepX;

		float ry0 = g_armRadiiY[i], rz0 = g_armRadiiZ[i];
		float ry1 = g_armRadiiY[i + 1], rz1 = g_armRadiiZ[i + 1];

		glBegin(GL_QUAD_STRIP);
		for (int j = 0; j <= ARM_SLICES; ++j)
		{
			float a = j * dtheta;
			float ca = cosf(a), sa = sinf(a);

			float t = clamp01(-sa);
			float f = 1.0f - ARM_BACK_FLATNESS * t;

			float y0 = ca * ry0;
			float z0 = sa * (rz0 * f);
			float y1 = ca * ry1;
			float z1 = sa * (rz1 * f);

			// --- Normal ---
			float nx = 0.0f;
			float ny = ca;
			float nz = sa;
			float len = sqrtf(nx * nx + ny * ny + nz * nz);
			nx /= len; ny /= len; nz /= len;

			float u = (float)j / (float)ARM_SLICES;
			float v0 = (float)i / (float)ARM_STACKS;
			float v1 = (float)(i + 1) / (float)ARM_STACKS;

			glNormal3f(nx, ny, nz);
			glTexCoord2f(u, v0); glVertex3f(x0, y0, z0);

			glNormal3f(nx, ny, nz);
			glTexCoord2f(u, v1); glVertex3f(x1, y1, z1);
		}
		glEnd();
	}

	// shoulder cap
	{
		float x = -halfL;
		float ry = g_armRadiiY[0], rz = g_armRadiiZ[0];
		glBegin(GL_TRIANGLE_FAN);
		glNormal3f(-1, 0, 0);
		glTexCoord2f(0.5f, 0.5f);
		glVertex3f(x, 0, 0);
		for (int j = 0; j <= ARM_SLICES; ++j) {
			float a = j * dtheta;
			float ca = cosf(a), sa = sinf(a);
			float t = clamp01(-sa);
			float f = 1.0f - ARM_BACK_FLATNESS * t;
			float u = 0.5f + 0.5f * ca;
			float v = 0.5f + 0.5f * sa;
			glTexCoord2f(u, v);
			glVertex3f(x, ca * ry, sa * rz * f);
		}
		glEnd();
	}

	// wrist cap
	{
		float x = halfL;
		float ry = g_armRadiiY[ARM_STACKS];
		float rz = g_armRadiiZ[ARM_STACKS];
		glBegin(GL_TRIANGLE_FAN);
		glNormal3f(1, 0, 0);
		glTexCoord2f(0.5f, 0.5f);
		glVertex3f(x, 0, 0);
		for (int j = 0; j <= ARM_SLICES; ++j) {
			float a = -j * dtheta;
			float ca = cosf(a), sa = sinf(a);
			float t = clamp01(-sa);
			float f = 1.0f - ARM_BACK_FLATNESS * t;
			float u = 0.5f + 0.5f * ca;
			float v = 0.5f + 0.5f * sa;
			glTexCoord2f(u, v);
			glVertex3f(x, ca * ry, sa * rz * f);
		}
		glEnd();
	}
}

// ================= Lower Arm Parameters and Draw Lower Arm =================
static const int LOWER_ARM_STACKS = 4;
static const int LOWER_ARM_SLICES = 16;
static const float LOWER_ARM_LENGTH = 0.15f;
static const float LOWER_ARM_BACK_FLATNESS = 0.1f;

static float g_lowerArmRadiiY[LOWER_ARM_STACKS + 1] = {
	0.065f,
	0.060f,
	0.055f,
	0.052f,
	0.050f
};
static float g_lowerArmRadiiZ[LOWER_ARM_STACKS + 1] = {
	0.055f,
	0.050f,
	0.045f,
	0.042f,
	0.040f
};

void drawLowerArm()
{
	const float halfL = LOWER_ARM_LENGTH * 0.5f;
	const float stepX = LOWER_ARM_LENGTH / LOWER_ARM_STACKS;
	const float dtheta = 2.0f * 3.14159f / LOWER_ARM_SLICES;

	// sides
	for (int i = 0; i < LOWER_ARM_STACKS; ++i)
	{
		float x0 = -halfL + i * stepX;
		float x1 = x0 + stepX;

		float ry0 = g_lowerArmRadiiY[i], rz0 = g_lowerArmRadiiZ[i];
		float ry1 = g_lowerArmRadiiY[i + 1], rz1 = g_lowerArmRadiiZ[i + 1];

		glBegin(GL_QUAD_STRIP);
		for (int j = 0; j <= LOWER_ARM_SLICES; ++j)
		{
			float a = j * dtheta;
			float ca = cosf(a), sa = sinf(a);

			float t = clamp01(-sa);
			float f = 1.0f - LOWER_ARM_BACK_FLATNESS * t;

			float y0 = ca * ry0;
			float z0 = sa * (rz0 * f);
			float y1 = ca * ry1;
			float z1 = sa * (rz1 * f);

			// --- Normal ---
			float nx = 0.0f;
			float ny = ca;
			float nz = sa;
			float len = sqrtf(nx * nx + ny * ny + nz * nz);
			if (len > 0.0f) { nx /= len; ny /= len; nz /= len; }

			glNormal3f(nx, ny, nz);
			glVertex3f(x0, y0, z0);

			glNormal3f(nx, ny, nz);
			glVertex3f(x1, y1, z1);
		}
		glEnd();
	}

	// elbow cap
	{
		float x = -halfL;
		float ry = g_lowerArmRadiiY[0], rz = g_lowerArmRadiiZ[0];
		glBegin(GL_TRIANGLE_FAN);
		glNormal3f(-1, 0, 0);
		glVertex3f(x, 0, 0);
		for (int j = 0; j <= LOWER_ARM_SLICES; ++j) {
			float a = j * dtheta;
			float ca = cosf(a), sa = sinf(a);
			float t = clamp01(-sa);
			float f = 1.0f - LOWER_ARM_BACK_FLATNESS * t;
			glVertex3f(x, ca * ry, sa * rz * f);
		}
		glEnd();
	}

	// wrist cap
	{
		float x = halfL;
		float ry = g_lowerArmRadiiY[LOWER_ARM_STACKS];
		float rz = g_lowerArmRadiiZ[LOWER_ARM_STACKS];
		glBegin(GL_TRIANGLE_FAN);
		glNormal3f(1, 0, 0);
		glVertex3f(x, 0, 0);
		for (int j = 0; j <= LOWER_ARM_SLICES; ++j) {
			float a = -j * dtheta;
			float ca = cosf(a), sa = sinf(a);
			float t = clamp01(-sa);
			float f = 1.0f - LOWER_ARM_BACK_FLATNESS * t;
			glVertex3f(x, ca * ry, sa * rz * f);
		}
		glEnd();
	}
}

// ================= Draw Upper Thigh, Lower Thigh =================
void drawUpperThigh() {
	glPushMatrix();
	glTranslatef(.005, .025, .0);
	glScalef(.8, 1, .85);
	glRotatef(-90, 0, 0, 1);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[currentTexIndex - 1]);
	glColor3f(1.0f, 1.0f, 1.0f);
	drawUpperArm();
	glDisable(GL_TEXTURE_2D);
	glPopMatrix();
	glColor3f(1.0f, 0.87f, 0.77f);
}

void drawLowerThigh() {
	glPushMatrix();
	glTranslatef(.005, -.15, .0);
	glScalef(.8, 1, .85);
	glRotatef(-90, 0, 0, 1);
	drawLowerArm();
	glPopMatrix();
}

// ================= Draw Elbow, Knee, Shoulder, Hip, Wrist with Sphere =================
void drawShoulder() {
	GLUquadric* quad = gluNewQuadric();

	gluQuadricDrawStyle(quad, GLU_FILL);
	gluQuadricNormals(quad, GLU_SMOOTH);
	gluQuadricTexture(quad, GL_TRUE);
	gluSphere(quad, 0.08, 30, 30);

	gluDeleteQuadric(quad);
}

void drawKnee() {
	GLUquadric* quad = gluNewQuadric();
	gluQuadricDrawStyle(quad, GLU_FILL);
	gluQuadricNormals(quad, GLU_SMOOTH);
	gluSphere(quad, .045, 30, 30);
	gluDeleteQuadric(quad);
}

void drawElbow() {
	GLUquadric* quad = gluNewQuadric();


	gluQuadricDrawStyle(quad, GLU_FILL);
	gluQuadricNormals(quad, GLU_SMOOTH);
	gluQuadricTexture(quad, GL_TRUE);
	gluSphere(quad, 0.05, 30, 30);

	gluDeleteQuadric(quad);
}

void drawHip() {
	GLUquadric* quad = gluNewQuadric();

	gluQuadricDrawStyle(quad, GLU_FILL);
	gluQuadricNormals(quad, GLU_SMOOTH);
	gluQuadricTexture(quad, GL_TRUE);

	gluSphere(quad, 0.07, 30, 30);

	gluDeleteQuadric(quad);
}

void drawWrist() {
	GLUquadric* quad = gluNewQuadric();
	gluQuadricDrawStyle(quad, GLU_FILL);
	gluQuadricNormals(quad, GLU_SMOOTH);
	gluSphere(quad, .035, 30, 30);
	gluDeleteQuadric(quad);
}

// ================= Shoes Vertices, Indices and Draw Shoes =================

GLfloat shoeVertices[][3] = {
	{ 0.155730f, -0.084631f, -0.350876f },
	{ 0.158108f, -0.096296f, -0.350015f },
	{ 0.171219f, -0.091307f, -0.346944f },
	{ 0.166258f, -0.074068f, -0.354185f },
	{ 0.148808f, -0.079270f, -0.358178f },
	{ 0.130292f, -0.084440f, -0.370095f },
	{ 0.129233f, -0.095744f, -0.372184f },
	{ 0.137562f, -0.070725f, -0.362261f },
	{ 0.149762f, -0.068708f, -0.361092f },
	{ 0.124513f, -0.073331f, -0.376584f },
	{ 0.179310f, -0.094725f, -0.357107f },
	{ 0.179230f, -0.081554f, -0.355701f },
	{ 0.162105f, -0.072918f, -0.365436f },
	{ 0.124318f, -0.088136f, -0.373005f },
	{ 0.159426f, -0.065545f, -0.366190f },
	{ 0.127013f, -0.082337f, -0.385268f },
	{ 0.174412f, -0.093127f, -0.380223f },
	{ 0.143883f, -0.093272f, -0.395435f },
	{ 0.131339f, -0.094425f, -0.387624f },
	{ 0.128158f, -0.085022f, -0.392012f },
	{ 0.183190f, -0.093376f, -0.367645f },
	{ 0.172371f, -0.076372f, -0.377075f },
	{ 0.125469f, -0.069468f, -0.386290f },
	{ 0.158723f, -0.060782f, -0.368892f },
	{ 0.132248f, -0.072858f, -0.393014f },
	{ 0.161795f, -0.064963f, -0.378290f },
	{ 0.180946f, -0.080955f, -0.368965f },
	{ 0.139243f, -0.081705f, -0.394713f },
	{ 0.164626f, -0.072902f, -0.375406f },
	{ 0.165694f, -0.083439f, -0.383962f },
	{ 0.143888f, -0.084657f, -0.396913f },
	{ 0.148998f, -0.074103f, -0.394744f },
	{ 0.160961f, -0.070418f, -0.385689f }
};

GLuint shoeIndices[][3] = {
	{ 1, 2, 0 },
	{ 13, 1, 0 },
	{ 0, 2, 3 },
	{ 5, 13, 0 },
	{ 0, 4, 5 },
	{ 5, 4, 7 },
	{ 9, 5, 7 },
	{ 7, 4, 8 },
	{ 0, 3, 12 },
	{ 4, 0, 12 },
	{ 5, 9, 15 },
	{ 15, 13, 5 },
	{ 21, 12, 3 },
	{ 19, 13, 15 },
	{ 13, 6, 1 },
	{ 11, 3, 2 },
	{ 1, 10, 2 },
	{ 6, 16, 1 },
	{ 12, 8, 4 },
	{ 1, 20, 10 },
	{ 12, 14, 8 },
	{ 10, 11, 2 },
	{ 17, 16, 6 },
	{ 13, 18, 6 },
	{ 10, 20, 11 },
	{ 19, 18, 13 },
	{ 11, 26, 3 },
	{ 9, 22, 15 },
	{ 12, 23, 14 },
	{ 28, 23, 12 },
	{ 20, 26, 11 },
	{ 3, 26, 21 },
	{ 22, 24, 15 },
	{ 28, 25, 23 },
	{ 18, 17, 6 },
	{ 28, 12, 21 },
	{ 19, 17, 18 },
	{ 15, 24, 27 },
	{ 16, 20, 1 },
	{ 15, 27, 19 },
	{ 28, 29, 25 },
	{ 19, 27, 30 },
	{ 28, 21, 29 },
	{ 20, 16, 26 },
	{ 19, 30, 17 },
	{ 32, 25, 29 },
	{ 24, 31, 27 },
	{ 16, 29, 21 },
	{ 29, 16, 17 },
	{ 30, 29, 17 },
	{ 30, 31, 29 },
	{ 31, 30, 27 },
	{ 31, 32, 29 },
	{ 21, 26, 16 }
};

GLfloat shoeNormals[][3] = {
	{ -0.426247f, 0.389822f, 0.816304f },
	{ -0.201393f, -0.818242f, 0.538443f },
	{ 0.260292f, -0.021370f, 0.965293f },
	{ 0.187915f, 0.873917f, 0.448282f },
	{ -0.192963f, 0.307350f, 0.931827f },
	{ -0.740893f, 0.150057f, 0.654645f },
	{ -0.314983f, -0.945000f, 0.088093f },
	{ -0.481460f, 0.019287f, 0.876256f },
	{ 0.221845f, 0.248309f, 0.942936f },
	{ -0.952548f, -0.185145f, 0.241605f },
	{ 0.640505f, -0.634728f, 0.432289f },
	{ 0.820185f, 0.323976f, 0.471525f },
	{ 0.420623f, 0.720133f, 0.551802f },
	{ -0.929742f, -0.029770f, 0.367007f },
	{ 0.661093f, 0.310136f, 0.683207f },
	{ -0.936211f, 0.129851f, -0.326570f },
	{ 0.567996f, -0.503123f, -0.651343f },
	{ 0.072068f, -0.604365f, -0.793442f },
	{ -0.604093f, -0.711226f, -0.359483f },
	{ -0.681244f, 0.013316f, -0.731935f },
	{ 0.849031f, -0.521914f, -0.082171f },
	{ 0.515071f, 0.752394f, -0.410617f },
	{ -0.893941f, -0.140997f, -0.425428f },
	{ 0.900906f, 0.351151f, 0.255072f },
	{ -0.497030f, -0.117713f, -0.859712f },
	{ 0.940203f, 0.314343f, -0.131177f },
	{ 0.819258f, 0.527672f, -0.224451f },
	{ -0.348808f, 0.268016f, -0.898054f },
	{ 0.794582f, 0.595503f, -0.118392f },
	{ 0.631890f, 0.184528f, -0.752771f },
	{ 0.043830f, 0.034441f, -0.998445f },
	{ 0.205654f, 0.123201f, -0.970839f },
	{ 0.780798f, 0.205557f, -0.590001f }
};

void drawShoe() {
	glBegin(GL_TRIANGLES);
	for (size_t i = 0; i < sizeof(shoeIndices) / sizeof(shoeIndices[0]); i++) {
		for (int j = 0; j < 3; j++) {
			GLuint idx = shoeIndices[i][j];
			glNormal3fv(shoeNormals[idx]);
			glVertex3fv(shoeVertices[idx]);
		}
	}
	glEnd();
}

// ================= Palm Vertices & Indices =================
GLfloat vertices[][3] = {
	{ 0.331095f, -0.164886f, -0.767095f },
	{ 0.333909f, -0.162131f, -0.765916f },
	{ 0.333419f, -0.152578f, -0.781370f },
	{ 0.331594f, -0.155330f, -0.786040f },
	{ 0.333363f, -0.162820f, -0.784735f },
	{ 0.333860f, -0.170519f, -0.763611f },
	{ 0.332261f, -0.169355f, -0.777165f },
	{ 0.288834f, -0.135694f, -0.822982f },
	{ 0.284613f, -0.129600f, -0.820453f },
	{ 0.336222f, -0.173942f, -0.773186f },
	{ 0.329950f, -0.168284f, -0.771319f },
	{ 0.336012f, -0.174246f, -0.765480f },
	{ 0.332429f, -0.156824f, -0.796480f },
	{ 0.340746f, -0.165930f, -0.785301f },
	{ 0.298418f, -0.135220f, -0.837379f },
	{ 0.293536f, -0.124100f, -0.836561f },
	{ 0.270343f, -0.142329f, -0.725608f },
	{ 0.272458f, -0.143735f, -0.723160f },
	{ 0.277564f, -0.145941f, -0.724083f },
	{ 0.284822f, -0.134667f, -0.735861f },
	{ 0.283746f, -0.120927f, -0.754985f },
	{ 0.290300f, -0.124436f, -0.753791f },
	{ 0.279230f, -0.131475f, -0.760580f },
	{ 0.283489f, -0.135102f, -0.759375f },
	{ 0.288587f, -0.134959f, -0.756074f },
	{ 0.279856f, -0.128802f, -0.736394f },
	{ 0.273210f, -0.137342f, -0.743294f },
	{ 0.279560f, -0.141697f, -0.743571f },
	{ 0.274518f, -0.130392f, -0.739224f },
	{ 0.278087f, -0.125551f, -0.755191f },
	{ 0.275801f, -0.140634f, -0.744102f },
	{ 0.281763f, -0.143147f, -0.729642f },
	{ 0.277682f, -0.142204f, -0.724350f },
	{ 0.269152f, -0.143957f, -0.728707f },
	{ 0.271609f, -0.148350f, -0.728574f },
	{ 0.284033f, -0.140395f, -0.741591f },
	{ 0.272018f, -0.144771f, -0.737009f },
	{ 0.280243f, -0.146893f, -0.731984f },
	{ 0.276737f, -0.147512f, -0.735182f },
	{ 0.276318f, -0.148385f, -0.726288f },
	{ 0.274527f, -0.130304f, -0.786737f },
	{ 0.260532f, -0.145476f, -0.740598f },
	{ 0.259597f, -0.141681f, -0.739937f },
	{ 0.263900f, -0.141731f, -0.738040f },
	{ 0.277233f, -0.131367f, -0.765346f },
	{ 0.276361f, -0.125247f, -0.760840f },
	{ 0.270837f, -0.121199f, -0.762187f },
	{ 0.268072f, -0.131735f, -0.769801f },
	{ 0.272642f, -0.133849f, -0.768177f },
	{ 0.269257f, -0.131357f, -0.747071f },
	{ 0.265493f, -0.128482f, -0.749799f },
	{ 0.264994f, -0.126678f, -0.765936f },
	{ 0.262479f, -0.135710f, -0.756714f },
	{ 0.265435f, -0.123708f, -0.762808f },
	{ 0.268426f, -0.141337f, -0.740802f },
	{ 0.258972f, -0.142610f, -0.745943f },
	{ 0.265629f, -0.146284f, -0.740693f },
	{ 0.271497f, -0.138202f, -0.755654f },
	{ 0.266721f, -0.138600f, -0.757513f },
	{ 0.270295f, -0.141469f, -0.745105f },
	{ 0.262008f, -0.145146f, -0.749000f },
	{ 0.268657f, -0.144388f, -0.749096f },
	{ 0.285662f, -0.150865f, -0.712748f },
	{ 0.289021f, -0.148454f, -0.712469f },
	{ 0.305323f, -0.134508f, -0.745384f },
	{ 0.305132f, -0.128328f, -0.744213f },
	{ 0.302130f, -0.123577f, -0.746559f },
	{ 0.295781f, -0.124080f, -0.749171f },
	{ 0.294746f, -0.133986f, -0.725017f },
	{ 0.287246f, -0.143133f, -0.732889f },
	{ 0.286415f, -0.136362f, -0.730009f },
	{ 0.290195f, -0.133505f, -0.725724f },
	{ 0.298538f, -0.137280f, -0.726992f },
	{ 0.294067f, -0.132395f, -0.755545f },
	{ 0.299650f, -0.138293f, -0.750174f },
	{ 0.295215f, -0.148114f, -0.719858f },
	{ 0.291622f, -0.152606f, -0.716179f },
	{ 0.282882f, -0.147274f, -0.715366f },
	{ 0.282242f, -0.149346f, -0.720596f },
	{ 0.283601f, -0.152340f, -0.716250f },
	{ 0.288492f, -0.154177f, -0.716890f },
	{ 0.297794f, -0.143003f, -0.730033f },
	{ 0.293724f, -0.145206f, -0.732613f },
	{ 0.284325f, -0.150899f, -0.723853f },
	{ 0.292372f, -0.151804f, -0.723481f },
	{ 0.289351f, -0.151284f, -0.726068f },
	{ 0.301561f, -0.135736f, -0.764483f },
	{ 0.297881f, -0.132884f, -0.766406f },
	{ 0.306557f, -0.135497f, -0.764257f },
	{ 0.310891f, -0.125729f, -0.760023f },
	{ 0.309197f, -0.119917f, -0.761495f },
	{ 0.303388f, -0.119605f, -0.758227f },
	{ 0.297771f, -0.122791f, -0.763435f },
	{ 0.301872f, -0.150324f, -0.719526f },
	{ 0.304886f, -0.149055f, -0.715715f },
	{ 0.310177f, -0.151324f, -0.717545f },
	{ 0.320981f, -0.125950f, -0.747169f },
	{ 0.312896f, -0.125285f, -0.749712f },
	{ 0.311630f, -0.136789f, -0.753057f },
	{ 0.315797f, -0.139699f, -0.750518f },
	{ 0.306792f, -0.134399f, -0.730828f },
	{ 0.302169f, -0.146628f, -0.727564f },
	{ 0.306548f, -0.143734f, -0.735631f },
	{ 0.324263f, -0.130789f, -0.749640f },
	{ 0.314801f, -0.134661f, -0.727879f },
	{ 0.314436f, -0.146257f, -0.723598f },
	{ 0.314172f, -0.145327f, -0.733579f },
	{ 0.309268f, -0.146854f, -0.715456f },
	{ 0.302656f, -0.145457f, -0.717591f },
	{ 0.306427f, -0.152672f, -0.718346f },
	{ 0.311185f, -0.133181f, -0.728606f },
	{ 0.311368f, -0.151417f, -0.725067f },
	{ 0.306695f, -0.151294f, -0.727288f },
	{ 0.317655f, -0.110213f, -0.840515f },
	{ 0.284117f, -0.124248f, -0.817410f },
	{ 0.276016f, -0.118938f, -0.788743f },
	{ 0.317511f, -0.122314f, -0.762489f },
	{ 0.323897f, -0.121223f, -0.768970f },
	{ 0.295138f, -0.130582f, -0.767337f },
	{ 0.281613f, -0.120242f, -0.774797f },
	{ 0.275584f, -0.118100f, -0.776654f },
	{ 0.281482f, -0.132057f, -0.776983f },
	{ 0.286002f, -0.133856f, -0.772681f },
	{ 0.292341f, -0.133855f, -0.770569f },
	{ 0.282188f, -0.128096f, -0.773884f },
	{ 0.313024f, -0.126808f, -0.761925f },
	{ 0.311650f, -0.131773f, -0.762828f },
	{ 0.296088f, -0.126205f, -0.765752f },
	{ 0.283354f, -0.120229f, -0.770142f },
	{ 0.289779f, -0.118327f, -0.765198f },
	{ 0.296540f, -0.120036f, -0.767366f },
	{ 0.290932f, -0.112848f, -0.777311f },
	{ 0.308220f, -0.114391f, -0.770962f },
	{ 0.300586f, -0.114261f, -0.776708f },
	{ 0.315448f, -0.119806f, -0.766643f },
	{ 0.325436f, -0.135164f, -0.764846f },
	{ 0.320857f, -0.138082f, -0.747450f },
	{ 0.319454f, -0.138714f, -0.764630f },
	{ 0.314591f, -0.137228f, -0.764503f },
	{ 0.318313f, -0.141537f, -0.782445f },
	{ 0.310196f, -0.132480f, -0.762938f },
	{ 0.310519f, -0.138883f, -0.771873f },
	{ 0.297287f, -0.135201f, -0.772882f },
	{ 0.292768f, -0.137480f, -0.788081f },
	{ 0.275523f, -0.132945f, -0.779982f },
	{ 0.341219f, -0.174504f, -0.766647f },
	{ 0.340911f, -0.170944f, -0.761943f },
	{ 0.342052f, -0.158917f, -0.771247f },
	{ 0.336621f, -0.165442f, -0.762127f },
	{ 0.340570f, -0.167189f, -0.761991f },
	{ 0.340471f, -0.143013f, -0.787925f },
	{ 0.336949f, -0.152807f, -0.777187f },
	{ 0.295940f, -0.141341f, -0.813753f },
	{ 0.283199f, -0.114634f, -0.788244f },
	{ 0.311013f, -0.112424f, -0.790214f },
	{ 0.324188f, -0.141577f, -0.781236f },
	{ 0.296050f, -0.117660f, -0.833302f },
	{ 0.330732f, -0.129624f, -0.777527f },
	{ 0.283993f, -0.115295f, -0.780373f },
	{ 0.331519f, -0.138266f, -0.784804f },
	{ 0.347032f, -0.159241f, -0.778042f },
	{ 0.346054f, -0.163326f, -0.782423f },
	{ 0.333676f, -0.144418f, -0.786856f },
	{ 0.346850f, -0.148004f, -0.799415f },
	{ 0.344898f, -0.142384f, -0.793508f },
	{ 0.334453f, -0.123765f, -0.797935f },
	{ 0.312441f, -0.144748f, -0.842135f },
	{ 0.306556f, -0.141607f, -0.832244f },
	{ 0.295095f, -0.140700f, -0.823479f },
	{ 0.328910f, -0.142835f, -0.785300f },
	{ 0.326414f, -0.117669f, -0.793353f },
	{ 0.308728f, -0.143767f, -0.819358f },
	{ 0.330460f, -0.116460f, -0.824422f },
	{ 0.330611f, -0.113746f, -0.836773f },
	{ 0.307403f, -0.112231f, -0.843671f },
	{ 0.300671f, -0.116030f, -0.845687f },
	{ 0.309722f, -0.139336f, -0.789561f },
	{ 0.307674f, -0.142863f, -0.805465f },
	{ 0.318604f, -0.148450f, -0.791782f },
	{ 0.317794f, -0.146030f, -0.829084f },
	{ 0.315277f, -0.149765f, -0.802877f },
	{ 0.337222f, -0.133050f, -0.792636f },
	{ 0.336345f, -0.137354f, -0.788851f },
	{ 0.322673f, -0.151738f, -0.807884f },
	{ 0.329450f, -0.149854f, -0.790201f },
	{ 0.328749f, -0.153341f, -0.795063f },
	{ 0.341829f, -0.153867f, -0.803177f },
	{ 0.332657f, -0.151763f, -0.809027f },
	{ 0.335876f, -0.142545f, -0.826931f },
	{ 0.340831f, -0.137746f, -0.833763f },
	{ 0.328782f, -0.146256f, -0.825238f },
	{ 0.331084f, -0.146653f, -0.836672f },
	{ 0.336938f, -0.146789f, -0.813953f },
	{ 0.338895f, -0.139028f, -0.824404f },
	{ 0.340519f, -0.141010f, -0.813976f },
	{ 0.336546f, -0.122780f, -0.823222f },
	{ 0.342079f, -0.135986f, -0.802350f },
	{ 0.339948f, -0.130262f, -0.822731f },
	{ 0.341321f, -0.125538f, -0.833659f },
	{ 0.298730f, -0.134609f, -0.846304f },
	{ 0.297214f, -0.124857f, -0.846757f }
};

GLuint indices[][3] = {
	{ 14, 7, 8 },
	{ 199, 14, 15 },
	{ 15, 8, 114 },
	{ 125, 97, 116 },
	{ 96, 117, 97 },
	{ 53, 46, 120 },
	{ 47, 144, 48 },
	{ 90, 125, 134 },
	{ 53, 120, 115 },
	{ 153, 113, 174 },
	{ 124, 119, 45 },
	{ 140, 138, 126 },
	{ 142, 143, 141 },
	{ 139, 137, 141 },
	{ 144, 40, 152 },
	{ 8, 40, 51 },
	{ 51, 114, 8 },
	{ 154, 133, 132 },
	{ 170, 134, 117 },
	{ 40, 8, 7 },
	{ 156, 114, 115 },
	{ 115, 153, 156 },
	{ 117, 96, 165 },
	{ 135, 157, 103 },
	{ 103, 165, 96 },
	{ 135, 137, 155 },
	{ 143, 122, 121 },
	{ 142, 87, 118 },
	{ 142, 86, 87 },
	{ 141, 86, 142 },
	{ 134, 116, 117 },
	{ 91, 90, 132 },
	{ 90, 134, 132 },
	{ 132, 133, 91 },
	{ 92, 91, 130 },
	{ 130, 131, 129 },
	{ 133, 131, 130 },
	{ 131, 158, 128 },
	{ 158, 120, 119 },
	{ 120, 158, 153 },
	{ 120, 153, 115 },
	{ 14, 167, 168 },
	{ 14, 199, 166 },
	{ 152, 171, 177 },
	{ 152, 168, 171 },
	{ 171, 167, 179 },
	{ 113, 154, 173 },
	{ 173, 170, 172 },
	{ 15, 175, 200 },
	{ 114, 156, 15 },
	{ 153, 174, 156 },
	{ 178, 155, 139 },
	{ 176, 139, 141 },
	{ 176, 141, 143 },
	{ 176, 180, 178 },
	{ 191, 190, 179 },
	{ 184, 2, 162 },
	{ 2, 184, 3 },
	{ 169, 162, 159 },
	{ 162, 182, 159 },
	{ 180, 177, 171 },
	{ 184, 178, 185 },
	{ 185, 178, 180 },
	{ 3, 184, 185 },
	{ 183, 180, 179 },
	{ 189, 188, 191 },
	{ 190, 191, 188 },
	{ 185, 12, 3 },
	{ 187, 179, 190 },
	{ 12, 183, 187 },
	{ 187, 190, 188 },
	{ 181, 182, 150 },
	{ 193, 188, 189 },
	{ 193, 189, 197 },
	{ 172, 165, 195 },
	{ 196, 197, 165 },
	{ 195, 165, 197 },
	{ 194, 193, 197 },
	{ 194, 197, 196 },
	{ 174, 200, 175 },
	{ 191, 166, 199 },
	{ 198, 199, 200 },
	{ 15, 14, 8 },
	{ 47, 51, 40 },
	{ 200, 199, 15 },
	{ 97, 117, 116 },
	{ 90, 89, 125 },
	{ 127, 118, 87 },
	{ 124, 45, 44 },
	{ 47, 40, 144 },
	{ 124, 44, 121 },
	{ 48, 144, 121 },
	{ 48, 121, 44 },
	{ 126, 125, 89 },
	{ 130, 127, 92 },
	{ 119, 124, 128 },
	{ 131, 153, 158 },
	{ 89, 140, 126 },
	{ 144, 152, 143 },
	{ 131, 133, 154 },
	{ 51, 115, 114 },
	{ 154, 132, 170 },
	{ 134, 170, 132 },
	{ 155, 137, 139 },
	{ 40, 168, 152 },
	{ 168, 40, 7 },
	{ 153, 131, 113 },
	{ 131, 154, 113 },
	{ 121, 144, 143 },
	{ 124, 121, 122 },
	{ 122, 143, 142 },
	{ 142, 123, 122 },
	{ 141, 88, 86 },
	{ 88, 141, 140 },
	{ 137, 138, 141 },
	{ 138, 140, 141 },
	{ 103, 157, 165 },
	{ 125, 116, 134 },
	{ 91, 133, 130 },
	{ 131, 128, 129 },
	{ 128, 158, 119 },
	{ 51, 53, 115 },
	{ 159, 157, 135 },
	{ 155, 159, 135 },
	{ 170, 117, 165 },
	{ 167, 14, 166 },
	{ 155, 169, 159 },
	{ 171, 168, 167 },
	{ 179, 167, 166 },
	{ 173, 154, 170 },
	{ 15, 156, 175 },
	{ 156, 174, 175 },
	{ 143, 152, 177 },
	{ 143, 177, 176 },
	{ 178, 139, 176 },
	{ 166, 191, 179 },
	{ 159, 182, 157 },
	{ 181, 157, 182 },
	{ 165, 157, 181 },
	{ 150, 182, 162 },
	{ 176, 177, 180 },
	{ 179, 180, 171 },
	{ 184, 155, 178 },
	{ 155, 184, 169 },
	{ 169, 184, 162 },
	{ 12, 185, 183 },
	{ 183, 185, 180 },
	{ 187, 183, 179 },
	{ 192, 187, 188 },
	{ 170, 165, 172 },
	{ 196, 165, 181 },
	{ 197, 189, 198 },
	{ 197, 198, 195 },
	{ 198, 200, 174 },
	{ 198, 174, 173 },
	{ 174, 113, 173 },
	{ 189, 191, 198 },
	{ 198, 191, 199 },
	{ 45, 119, 120 },
	{ 45, 120, 46 },
	{ 118, 123, 142 },
	{ 198, 173, 172 },
	{ 198, 172, 195 },
	{ 168, 7, 14 },
	{ 194, 192, 188 },
	{ 194, 188, 193 }
};

// ================= Draw Fingers Vertices & Indices ================

// ShiZhi
GLfloat vertices_shizhiUp[][3] = {
	{ 0.331095f, -0.164886f, -0.767095f },
	{ 0.333909f, -0.162131f, -0.765916f },
	{ 0.333419f, -0.152578f, -0.781370f },
	{ 0.331594f, -0.155330f, -0.786040f },
	{ 0.333363f, -0.162820f, -0.784735f },
	{ 0.333860f, -0.170519f, -0.763611f },
	{ 0.332261f, -0.169355f, -0.777165f },
	{ 0.288834f, -0.135694f, -0.822982f },
	{ 0.284613f, -0.129600f, -0.820453f },
	{ 0.336222f, -0.173942f, -0.773186f },
	{ 0.329950f, -0.168284f, -0.771319f },
	{ 0.336012f, -0.174246f, -0.765480f },
	{ 0.332429f, -0.156824f, -0.796480f },
	{ 0.340746f, -0.165930f, -0.785301f },
	{ 0.298418f, -0.135220f, -0.837379f },
	{ 0.293536f, -0.124100f, -0.836561f },
	{ 0.270343f, -0.142329f, -0.725608f },
	{ 0.272458f, -0.143735f, -0.723160f },
	{ 0.277564f, -0.145941f, -0.724083f },
	{ 0.284822f, -0.134667f, -0.735861f },
	{ 0.283746f, -0.120927f, -0.754985f },
	{ 0.290300f, -0.124436f, -0.753791f },
	{ 0.279230f, -0.131475f, -0.760580f },
	{ 0.283489f, -0.135102f, -0.759375f },
	{ 0.288587f, -0.134959f, -0.756074f },
	{ 0.279856f, -0.128802f, -0.736394f },
	{ 0.273210f, -0.137342f, -0.743294f },
	{ 0.279560f, -0.141697f, -0.743571f },
	{ 0.274518f, -0.130392f, -0.739224f },
	{ 0.278087f, -0.125551f, -0.755191f },
	{ 0.275801f, -0.140634f, -0.744102f },
	{ 0.281763f, -0.143147f, -0.729642f },
	{ 0.277682f, -0.142204f, -0.724350f },
	{ 0.269152f, -0.143957f, -0.728707f },
	{ 0.271609f, -0.148350f, -0.728574f },
	{ 0.284033f, -0.140395f, -0.741591f },
	{ 0.272018f, -0.144771f, -0.737009f },
	{ 0.280243f, -0.146893f, -0.731984f },
	{ 0.276737f, -0.147512f, -0.735182f },
	{ 0.276318f, -0.148385f, -0.726288f },
	{ 0.274527f, -0.130304f, -0.786737f },
	{ 0.260532f, -0.145476f, -0.740598f },
	{ 0.259597f, -0.141681f, -0.739937f },
	{ 0.263900f, -0.141731f, -0.738040f },
	{ 0.277233f, -0.131367f, -0.765346f },
	{ 0.276361f, -0.125247f, -0.760840f },
	{ 0.270837f, -0.121199f, -0.762187f },
	{ 0.268072f, -0.131735f, -0.769801f },
	{ 0.272642f, -0.133849f, -0.768177f },
	{ 0.269257f, -0.131357f, -0.747071f },
	{ 0.265493f, -0.128482f, -0.749799f },
	{ 0.264994f, -0.126678f, -0.765936f },
	{ 0.262479f, -0.135710f, -0.756714f },
	{ 0.265435f, -0.123708f, -0.762808f },
	{ 0.268426f, -0.141337f, -0.740802f },
	{ 0.258972f, -0.142610f, -0.745943f },
	{ 0.265629f, -0.146284f, -0.740693f },
	{ 0.271497f, -0.138202f, -0.755654f },
	{ 0.266721f, -0.138600f, -0.757513f },
	{ 0.270295f, -0.141469f, -0.745105f },
	{ 0.262008f, -0.145146f, -0.749000f },
	{ 0.268657f, -0.144388f, -0.749096f },
	{ 0.285662f, -0.150865f, -0.712748f },
	{ 0.289021f, -0.148454f, -0.712469f },
	{ 0.305323f, -0.134508f, -0.745384f },
	{ 0.305132f, -0.128328f, -0.744213f },
	{ 0.302130f, -0.123577f, -0.746559f },
	{ 0.295781f, -0.124080f, -0.749171f },
	{ 0.294746f, -0.133986f, -0.725017f },
	{ 0.287246f, -0.143133f, -0.732889f },
	{ 0.286415f, -0.136362f, -0.730009f },
	{ 0.290195f, -0.133505f, -0.725724f },
	{ 0.298538f, -0.137280f, -0.726992f },
	{ 0.294067f, -0.132395f, -0.755545f },
	{ 0.299650f, -0.138293f, -0.750174f },
	{ 0.295215f, -0.148114f, -0.719858f },
	{ 0.291622f, -0.152606f, -0.716179f },
	{ 0.282882f, -0.147274f, -0.715366f },
	{ 0.282242f, -0.149346f, -0.720596f },
	{ 0.283601f, -0.152340f, -0.716250f },
	{ 0.288492f, -0.154177f, -0.716890f },
	{ 0.297794f, -0.143003f, -0.730033f },
	{ 0.293724f, -0.145206f, -0.732613f },
	{ 0.284325f, -0.150899f, -0.723853f },
	{ 0.292372f, -0.151804f, -0.723481f },
	{ 0.289351f, -0.151284f, -0.726068f },
	{ 0.301561f, -0.135736f, -0.764483f },
	{ 0.297881f, -0.132884f, -0.766406f },
	{ 0.306557f, -0.135497f, -0.764257f },
	{ 0.310891f, -0.125729f, -0.760023f },
	{ 0.309197f, -0.119917f, -0.761495f },
	{ 0.303388f, -0.119605f, -0.758227f },
	{ 0.297771f, -0.122791f, -0.763435f },
	{ 0.301872f, -0.150324f, -0.719526f },
	{ 0.304886f, -0.149055f, -0.715715f },
	{ 0.310177f, -0.151324f, -0.717545f },
	{ 0.320981f, -0.125950f, -0.747169f },
	{ 0.312896f, -0.125285f, -0.749712f },
	{ 0.311630f, -0.136789f, -0.753057f },
	{ 0.315797f, -0.139699f, -0.750518f },
	{ 0.306792f, -0.134399f, -0.730828f },
	{ 0.302169f, -0.146628f, -0.727564f },
	{ 0.306548f, -0.143734f, -0.735631f },
	{ 0.324263f, -0.130789f, -0.749640f },
	{ 0.314801f, -0.134661f, -0.727879f },
	{ 0.314436f, -0.146257f, -0.723598f },
	{ 0.314172f, -0.145327f, -0.733579f },
	{ 0.309268f, -0.146854f, -0.715456f },
	{ 0.302656f, -0.145457f, -0.717591f },
	{ 0.306427f, -0.152672f, -0.718346f },
	{ 0.311185f, -0.133181f, -0.728606f },
	{ 0.311368f, -0.151417f, -0.725067f },
	{ 0.306695f, -0.151294f, -0.727288f },
	{ 0.317655f, -0.110213f, -0.840515f },
	{ 0.284117f, -0.124248f, -0.817410f },
	{ 0.276016f, -0.118938f, -0.788743f },
	{ 0.317511f, -0.122314f, -0.762489f },
	{ 0.323897f, -0.121223f, -0.768970f },
	{ 0.295138f, -0.130582f, -0.767337f },
	{ 0.281613f, -0.120242f, -0.774797f },
	{ 0.275584f, -0.118100f, -0.776654f },
	{ 0.281482f, -0.132057f, -0.776983f },
	{ 0.286002f, -0.133856f, -0.772681f },
	{ 0.292341f, -0.133855f, -0.770569f },
	{ 0.282188f, -0.128096f, -0.773884f },
	{ 0.313024f, -0.126808f, -0.761925f },
	{ 0.311650f, -0.131773f, -0.762828f },
	{ 0.296088f, -0.126205f, -0.765752f },
	{ 0.283354f, -0.120229f, -0.770142f },
	{ 0.289779f, -0.118327f, -0.765198f },
	{ 0.296540f, -0.120036f, -0.767366f },
	{ 0.290932f, -0.112848f, -0.777311f },
	{ 0.308220f, -0.114391f, -0.770962f },
	{ 0.300586f, -0.114261f, -0.776708f },
	{ 0.315448f, -0.119806f, -0.766643f },
	{ 0.325436f, -0.135164f, -0.764846f },
	{ 0.320857f, -0.138082f, -0.747450f },
	{ 0.319454f, -0.138714f, -0.764630f },
	{ 0.314591f, -0.137228f, -0.764503f },
	{ 0.318313f, -0.141537f, -0.782445f },
	{ 0.310196f, -0.132480f, -0.762938f },
	{ 0.310519f, -0.138883f, -0.771873f },
	{ 0.297287f, -0.135201f, -0.772882f },
	{ 0.292768f, -0.137480f, -0.788081f },
	{ 0.275523f, -0.132945f, -0.779982f },
	{ 0.341219f, -0.174504f, -0.766647f },
	{ 0.340911f, -0.170944f, -0.761943f },
	{ 0.342052f, -0.158917f, -0.771247f },
	{ 0.336621f, -0.165442f, -0.762127f },
	{ 0.340570f, -0.167189f, -0.761991f },
	{ 0.340471f, -0.143013f, -0.787925f },
	{ 0.336949f, -0.152807f, -0.777187f },
	{ 0.295940f, -0.141341f, -0.813753f },
	{ 0.283199f, -0.114634f, -0.788244f },
	{ 0.311013f, -0.112424f, -0.790214f },
	{ 0.324188f, -0.141577f, -0.781236f },
	{ 0.296050f, -0.117660f, -0.833302f },
	{ 0.330732f, -0.129624f, -0.777527f },
	{ 0.283993f, -0.115295f, -0.780373f },
	{ 0.331519f, -0.138266f, -0.784804f },
	{ 0.347032f, -0.159241f, -0.778042f },
	{ 0.346054f, -0.163326f, -0.782423f },
	{ 0.333676f, -0.144418f, -0.786856f },
	{ 0.346850f, -0.148004f, -0.799415f },
	{ 0.344898f, -0.142384f, -0.793508f },
	{ 0.334453f, -0.123765f, -0.797935f },
	{ 0.312441f, -0.144748f, -0.842135f },
	{ 0.306556f, -0.141607f, -0.832244f },
	{ 0.295095f, -0.140700f, -0.823479f },
	{ 0.328910f, -0.142835f, -0.785300f },
	{ 0.326414f, -0.117669f, -0.793353f },
	{ 0.308728f, -0.143767f, -0.819358f },
	{ 0.330460f, -0.116460f, -0.824422f },
	{ 0.330611f, -0.113746f, -0.836773f },
	{ 0.307403f, -0.112231f, -0.843671f },
	{ 0.300671f, -0.116030f, -0.845687f },
	{ 0.309722f, -0.139336f, -0.789561f },
	{ 0.307674f, -0.142863f, -0.805465f },
	{ 0.318604f, -0.148450f, -0.791782f },
	{ 0.317794f, -0.146030f, -0.829084f },
	{ 0.315277f, -0.149765f, -0.802877f },
	{ 0.337222f, -0.133050f, -0.792636f },
	{ 0.336345f, -0.137354f, -0.788851f },
	{ 0.322673f, -0.151738f, -0.807884f },
	{ 0.329450f, -0.149854f, -0.790201f },
	{ 0.328749f, -0.153341f, -0.795063f },
	{ 0.341829f, -0.153867f, -0.803177f },
	{ 0.332657f, -0.151763f, -0.809027f },
	{ 0.335876f, -0.142545f, -0.826931f },
	{ 0.340831f, -0.137746f, -0.833763f },
	{ 0.328782f, -0.146256f, -0.825238f },
	{ 0.331084f, -0.146653f, -0.836672f },
	{ 0.336938f, -0.146789f, -0.813953f },
	{ 0.338895f, -0.139028f, -0.824404f },
	{ 0.340519f, -0.141010f, -0.813976f },
	{ 0.336546f, -0.122780f, -0.823222f },
	{ 0.342079f, -0.135986f, -0.802350f },
	{ 0.339948f, -0.130262f, -0.822731f },
	{ 0.341321f, -0.125538f, -0.833659f },
	{ 0.298730f, -0.134609f, -0.846304f },
	{ 0.297214f, -0.124857f, -0.846757f }
};

GLuint indices_shizhiUp[][3] = {
	{ 105, 107, 95 },
	{ 105, 95, 111 },
	{ 106, 112, 102 },
	{ 93, 112, 109 },
	{ 112, 111, 109 },
	{ 109, 111, 95 },
	{ 106, 105, 111 },
	{ 107, 108, 94 },
	{ 108, 110, 100 },
	{ 108, 93, 94 },
	{ 94, 95, 107 },
	{ 94, 109, 95 },
	{ 108, 101, 93 },
	{ 94, 93, 109 },
	{ 108, 100, 101 },
	{ 106, 111, 112 },
	{ 102, 112, 101 },
	{ 110, 108, 107 },
	{ 93, 101, 112 },
	{ 105, 104, 107 },
	{ 107, 104, 110 }
};

GLfloat vertices_shizhiMiddle[][3] = {
	{ 0.331095f, -0.164886f, -0.767095f },
	{ 0.333909f, -0.162131f, -0.765916f },
	{ 0.333419f, -0.152578f, -0.781370f },
	{ 0.331594f, -0.155330f, -0.786040f },
	{ 0.333363f, -0.162820f, -0.784735f },
	{ 0.333860f, -0.170519f, -0.763611f },
	{ 0.332261f, -0.169355f, -0.777165f },
	{ 0.288834f, -0.135694f, -0.822982f },
	{ 0.284613f, -0.129600f, -0.820453f },
	{ 0.336222f, -0.173942f, -0.773186f },
	{ 0.329950f, -0.168284f, -0.771319f },
	{ 0.336012f, -0.174246f, -0.765480f },
	{ 0.332429f, -0.156824f, -0.796480f },
	{ 0.340746f, -0.165930f, -0.785301f },
	{ 0.298418f, -0.135220f, -0.837379f },
	{ 0.293536f, -0.124100f, -0.836561f },
	{ 0.270343f, -0.142329f, -0.725608f },
	{ 0.272458f, -0.143735f, -0.723160f },
	{ 0.277564f, -0.145941f, -0.724083f },
	{ 0.284822f, -0.134667f, -0.735861f },
	{ 0.283746f, -0.120927f, -0.754985f },
	{ 0.290300f, -0.124436f, -0.753791f },
	{ 0.279230f, -0.131475f, -0.760580f },
	{ 0.283489f, -0.135102f, -0.759375f },
	{ 0.288587f, -0.134959f, -0.756074f },
	{ 0.279856f, -0.128802f, -0.736394f },
	{ 0.273210f, -0.137342f, -0.743294f },
	{ 0.279560f, -0.141697f, -0.743571f },
	{ 0.274518f, -0.130392f, -0.739224f },
	{ 0.278087f, -0.125551f, -0.755191f },
	{ 0.275801f, -0.140634f, -0.744102f },
	{ 0.281763f, -0.143147f, -0.729642f },
	{ 0.277682f, -0.142204f, -0.724350f },
	{ 0.269152f, -0.143957f, -0.728707f },
	{ 0.271609f, -0.148350f, -0.728574f },
	{ 0.284033f, -0.140395f, -0.741591f },
	{ 0.272018f, -0.144771f, -0.737009f },
	{ 0.280243f, -0.146893f, -0.731984f },
	{ 0.276737f, -0.147512f, -0.735182f },
	{ 0.276318f, -0.148385f, -0.726288f },
	{ 0.274527f, -0.130304f, -0.786737f },
	{ 0.260532f, -0.145476f, -0.740598f },
	{ 0.259597f, -0.141681f, -0.739937f },
	{ 0.263900f, -0.141731f, -0.738040f },
	{ 0.277233f, -0.131367f, -0.765346f },
	{ 0.276361f, -0.125247f, -0.760840f },
	{ 0.270837f, -0.121199f, -0.762187f },
	{ 0.268072f, -0.131735f, -0.769801f },
	{ 0.272642f, -0.133849f, -0.768177f },
	{ 0.269257f, -0.131357f, -0.747071f },
	{ 0.265493f, -0.128482f, -0.749799f },
	{ 0.264994f, -0.126678f, -0.765936f },
	{ 0.262479f, -0.135710f, -0.756714f },
	{ 0.265435f, -0.123708f, -0.762808f },
	{ 0.268426f, -0.141337f, -0.740802f },
	{ 0.258972f, -0.142610f, -0.745943f },
	{ 0.265629f, -0.146284f, -0.740693f },
	{ 0.271497f, -0.138202f, -0.755654f },
	{ 0.266721f, -0.138600f, -0.757513f },
	{ 0.270295f, -0.141469f, -0.745105f },
	{ 0.262008f, -0.145146f, -0.749000f },
	{ 0.268657f, -0.144388f, -0.749096f },
	{ 0.285662f, -0.150865f, -0.712748f },
	{ 0.289021f, -0.148454f, -0.712469f },
	{ 0.305323f, -0.134508f, -0.745384f },
	{ 0.305132f, -0.128328f, -0.744213f },
	{ 0.302130f, -0.123577f, -0.746559f },
	{ 0.295781f, -0.124080f, -0.749171f },
	{ 0.294746f, -0.133986f, -0.725017f },
	{ 0.287246f, -0.143133f, -0.732889f },
	{ 0.286415f, -0.136362f, -0.730009f },
	{ 0.290195f, -0.133505f, -0.725724f },
	{ 0.298538f, -0.137280f, -0.726992f },
	{ 0.294067f, -0.132395f, -0.755545f },
	{ 0.299650f, -0.138293f, -0.750174f },
	{ 0.295215f, -0.148114f, -0.719858f },
	{ 0.291622f, -0.152606f, -0.716179f },
	{ 0.282882f, -0.147274f, -0.715366f },
	{ 0.282242f, -0.149346f, -0.720596f },
	{ 0.283601f, -0.152340f, -0.716250f },
	{ 0.288492f, -0.154177f, -0.716890f },
	{ 0.297794f, -0.143003f, -0.730033f },
	{ 0.293724f, -0.145206f, -0.732613f },
	{ 0.284325f, -0.150899f, -0.723853f },
	{ 0.292372f, -0.151804f, -0.723481f },
	{ 0.289351f, -0.151284f, -0.726068f },
	{ 0.301561f, -0.135736f, -0.764483f },
	{ 0.297881f, -0.132884f, -0.766406f },
	{ 0.306557f, -0.135497f, -0.764257f },
	{ 0.310891f, -0.125729f, -0.760023f },
	{ 0.309197f, -0.119917f, -0.761495f },
	{ 0.303388f, -0.119605f, -0.758227f },
	{ 0.297771f, -0.122791f, -0.763435f },
	{ 0.301872f, -0.150324f, -0.719526f },
	{ 0.304886f, -0.149055f, -0.715715f },
	{ 0.310177f, -0.151324f, -0.717545f },
	{ 0.320981f, -0.125950f, -0.747169f },
	{ 0.312896f, -0.125285f, -0.749712f },
	{ 0.311630f, -0.136789f, -0.753057f },
	{ 0.315797f, -0.139699f, -0.750518f },
	{ 0.306792f, -0.134399f, -0.730828f },
	{ 0.302169f, -0.146628f, -0.727564f },
	{ 0.306548f, -0.143734f, -0.735631f },
	{ 0.324263f, -0.130789f, -0.749640f },
	{ 0.314801f, -0.134661f, -0.727879f },
	{ 0.314436f, -0.146257f, -0.723598f },
	{ 0.314172f, -0.145327f, -0.733579f },
	{ 0.309268f, -0.146854f, -0.715456f },
	{ 0.302656f, -0.145457f, -0.717591f },
	{ 0.306427f, -0.152672f, -0.718346f },
	{ 0.311185f, -0.133181f, -0.728606f },
	{ 0.311368f, -0.151417f, -0.725067f },
	{ 0.306695f, -0.151294f, -0.727288f },
	{ 0.317655f, -0.110213f, -0.840515f },
	{ 0.284117f, -0.124248f, -0.817410f },
	{ 0.276016f, -0.118938f, -0.788743f },
	{ 0.317511f, -0.122314f, -0.762489f },
	{ 0.323897f, -0.121223f, -0.768970f },
	{ 0.295138f, -0.130582f, -0.767337f },
	{ 0.281613f, -0.120242f, -0.774797f },
	{ 0.275584f, -0.118100f, -0.776654f },
	{ 0.281482f, -0.132057f, -0.776983f },
	{ 0.286002f, -0.133856f, -0.772681f },
	{ 0.292341f, -0.133855f, -0.770569f },
	{ 0.282188f, -0.128096f, -0.773884f },
	{ 0.313024f, -0.126808f, -0.761925f },
	{ 0.311650f, -0.131773f, -0.762828f },
	{ 0.296088f, -0.126205f, -0.765752f },
	{ 0.283354f, -0.120229f, -0.770142f },
	{ 0.289779f, -0.118327f, -0.765198f },
	{ 0.296540f, -0.120036f, -0.767366f },
	{ 0.290932f, -0.112848f, -0.777311f },
	{ 0.308220f, -0.114391f, -0.770962f },
	{ 0.300586f, -0.114261f, -0.776708f },
	{ 0.315448f, -0.119806f, -0.766643f },
	{ 0.325436f, -0.135164f, -0.764846f },
	{ 0.320857f, -0.138082f, -0.747450f },
	{ 0.319454f, -0.138714f, -0.764630f },
	{ 0.314591f, -0.137228f, -0.764503f },
	{ 0.318313f, -0.141537f, -0.782445f },
	{ 0.310196f, -0.132480f, -0.762938f },
	{ 0.310519f, -0.138883f, -0.771873f },
	{ 0.297287f, -0.135201f, -0.772882f },
	{ 0.292768f, -0.137480f, -0.788081f },
	{ 0.275523f, -0.132945f, -0.779982f },
	{ 0.341219f, -0.174504f, -0.766647f },
	{ 0.340911f, -0.170944f, -0.761943f },
	{ 0.342052f, -0.158917f, -0.771247f },
	{ 0.336621f, -0.165442f, -0.762127f },
	{ 0.340570f, -0.167189f, -0.761991f },
	{ 0.340471f, -0.143013f, -0.787925f },
	{ 0.336949f, -0.152807f, -0.777187f },
	{ 0.295940f, -0.141341f, -0.813753f },
	{ 0.283199f, -0.114634f, -0.788244f },
	{ 0.311013f, -0.112424f, -0.790214f },
	{ 0.324188f, -0.141577f, -0.781236f },
	{ 0.296050f, -0.117660f, -0.833302f },
	{ 0.330732f, -0.129624f, -0.777527f },
	{ 0.283993f, -0.115295f, -0.780373f },
	{ 0.331519f, -0.138266f, -0.784804f },
	{ 0.347032f, -0.159241f, -0.778042f },
	{ 0.346054f, -0.163326f, -0.782423f },
	{ 0.333676f, -0.144418f, -0.786856f },
	{ 0.346850f, -0.148004f, -0.799415f },
	{ 0.344898f, -0.142384f, -0.793508f },
	{ 0.334453f, -0.123765f, -0.797935f },
	{ 0.312441f, -0.144748f, -0.842135f },
	{ 0.306556f, -0.141607f, -0.832244f },
	{ 0.295095f, -0.140700f, -0.823479f },
	{ 0.328910f, -0.142835f, -0.785300f },
	{ 0.326414f, -0.117669f, -0.793353f },
	{ 0.308728f, -0.143767f, -0.819358f },
	{ 0.330460f, -0.116460f, -0.824422f },
	{ 0.330611f, -0.113746f, -0.836773f },
	{ 0.307403f, -0.112231f, -0.843671f },
	{ 0.300671f, -0.116030f, -0.845687f },
	{ 0.309722f, -0.139336f, -0.789561f },
	{ 0.307674f, -0.142863f, -0.805465f },
	{ 0.318604f, -0.148450f, -0.791782f },
	{ 0.317794f, -0.146030f, -0.829084f },
	{ 0.315277f, -0.149765f, -0.802877f },
	{ 0.337222f, -0.133050f, -0.792636f },
	{ 0.336345f, -0.137354f, -0.788851f },
	{ 0.322673f, -0.151738f, -0.807884f },
	{ 0.329450f, -0.149854f, -0.790201f },
	{ 0.328749f, -0.153341f, -0.795063f },
	{ 0.341829f, -0.153867f, -0.803177f },
	{ 0.332657f, -0.151763f, -0.809027f },
	{ 0.335876f, -0.142545f, -0.826931f },
	{ 0.340831f, -0.137746f, -0.833763f },
	{ 0.328782f, -0.146256f, -0.825238f },
	{ 0.331084f, -0.146653f, -0.836672f },
	{ 0.336938f, -0.146789f, -0.813953f },
	{ 0.338895f, -0.139028f, -0.824404f },
	{ 0.340519f, -0.141010f, -0.813976f },
	{ 0.336546f, -0.122780f, -0.823222f },
	{ 0.342079f, -0.135986f, -0.802350f },
	{ 0.339948f, -0.130262f, -0.822731f },
	{ 0.341321f, -0.125538f, -0.833659f },
	{ 0.298730f, -0.134609f, -0.846304f },
	{ 0.297214f, -0.124857f, -0.846757f }
};

GLuint indices_shizhiMiddle[][3] = {
	{ 100, 97, 101 },
	{ 97, 125, 101 },
	{ 104, 103, 96 },
	{ 103, 104, 105 },
	{ 98, 102, 125 },
	{ 106, 99, 136 },
	{ 136, 103, 105 },
	{ 99, 102, 98 },
	{ 106, 112, 102 },
	{ 106, 105, 111 },
	{ 125, 97, 116 },
	{ 110, 96, 97 },
	{ 125, 102, 101 },
	{ 106, 136, 105 },
	{ 96, 110, 104 },
	{ 97, 100, 110 },
	{ 99, 106, 102 },
	{ 106, 111, 112 },
	{ 102, 112, 101 }
};

GLfloat vertices_shizhiDown[][3] = {
	{ 0.331095f, -0.164886f, -0.767095f },
	{ 0.333909f, -0.162131f, -0.765916f },
	{ 0.333419f, -0.152578f, -0.781370f },
	{ 0.331594f, -0.155330f, -0.786040f },
	{ 0.333363f, -0.162820f, -0.784735f },
	{ 0.333860f, -0.170519f, -0.763611f },
	{ 0.332261f, -0.169355f, -0.777165f },
	{ 0.288834f, -0.135694f, -0.822982f },
	{ 0.284613f, -0.129600f, -0.820453f },
	{ 0.336222f, -0.173942f, -0.773186f },
	{ 0.329950f, -0.168284f, -0.771319f },
	{ 0.336012f, -0.174246f, -0.765480f },
	{ 0.332429f, -0.156824f, -0.796480f },
	{ 0.340746f, -0.165930f, -0.785301f },
	{ 0.298418f, -0.135220f, -0.837379f },
	{ 0.293536f, -0.124100f, -0.836561f },
	{ 0.270343f, -0.142329f, -0.725608f },
	{ 0.272458f, -0.143735f, -0.723160f },
	{ 0.277564f, -0.145941f, -0.724083f },
	{ 0.284822f, -0.134667f, -0.735861f },
	{ 0.283746f, -0.120927f, -0.754985f },
	{ 0.290300f, -0.124436f, -0.753791f },
	{ 0.279230f, -0.131475f, -0.760580f },
	{ 0.283489f, -0.135102f, -0.759375f },
	{ 0.288587f, -0.134959f, -0.756074f },
	{ 0.279856f, -0.128802f, -0.736394f },
	{ 0.273210f, -0.137342f, -0.743294f },
	{ 0.279560f, -0.141697f, -0.743571f },
	{ 0.274518f, -0.130392f, -0.739224f },
	{ 0.278087f, -0.125551f, -0.755191f },
	{ 0.275801f, -0.140634f, -0.744102f },
	{ 0.281763f, -0.143147f, -0.729642f },
	{ 0.277682f, -0.142204f, -0.724350f },
	{ 0.269152f, -0.143957f, -0.728707f },
	{ 0.271609f, -0.148350f, -0.728574f },
	{ 0.284033f, -0.140395f, -0.741591f },
	{ 0.272018f, -0.144771f, -0.737009f },
	{ 0.280243f, -0.146893f, -0.731984f },
	{ 0.276737f, -0.147512f, -0.735182f },
	{ 0.276318f, -0.148385f, -0.726288f },
	{ 0.274527f, -0.130304f, -0.786737f },
	{ 0.260532f, -0.145476f, -0.740598f },
	{ 0.259597f, -0.141681f, -0.739937f },
	{ 0.263900f, -0.141731f, -0.738040f },
	{ 0.277233f, -0.131367f, -0.765346f },
	{ 0.276361f, -0.125247f, -0.760840f },
	{ 0.270837f, -0.121199f, -0.762187f },
	{ 0.268072f, -0.131735f, -0.769801f },
	{ 0.272642f, -0.133849f, -0.768177f },
	{ 0.269257f, -0.131357f, -0.747071f },
	{ 0.265493f, -0.128482f, -0.749799f },
	{ 0.264994f, -0.126678f, -0.765936f },
	{ 0.262479f, -0.135710f, -0.756714f },
	{ 0.265435f, -0.123708f, -0.762808f },
	{ 0.268426f, -0.141337f, -0.740802f },
	{ 0.258972f, -0.142610f, -0.745943f },
	{ 0.265629f, -0.146284f, -0.740693f },
	{ 0.271497f, -0.138202f, -0.755654f },
	{ 0.266721f, -0.138600f, -0.757513f },
	{ 0.270295f, -0.141469f, -0.745105f },
	{ 0.262008f, -0.145146f, -0.749000f },
	{ 0.268657f, -0.144388f, -0.749096f },
	{ 0.285662f, -0.150865f, -0.712748f },
	{ 0.289021f, -0.148454f, -0.712469f },
	{ 0.305323f, -0.134508f, -0.745384f },
	{ 0.305132f, -0.128328f, -0.744213f },
	{ 0.302130f, -0.123577f, -0.746559f },
	{ 0.295781f, -0.124080f, -0.749171f },
	{ 0.294746f, -0.133986f, -0.725017f },
	{ 0.287246f, -0.143133f, -0.732889f },
	{ 0.286415f, -0.136362f, -0.730009f },
	{ 0.290195f, -0.133505f, -0.725724f },
	{ 0.298538f, -0.137280f, -0.726992f },
	{ 0.294067f, -0.132395f, -0.755545f },
	{ 0.299650f, -0.138293f, -0.750174f },
	{ 0.295215f, -0.148114f, -0.719858f },
	{ 0.291622f, -0.152606f, -0.716179f },
	{ 0.282882f, -0.147274f, -0.715366f },
	{ 0.282242f, -0.149346f, -0.720596f },
	{ 0.283601f, -0.152340f, -0.716250f },
	{ 0.288492f, -0.154177f, -0.716890f },
	{ 0.297794f, -0.143003f, -0.730033f },
	{ 0.293724f, -0.145206f, -0.732613f },
	{ 0.284325f, -0.150899f, -0.723853f },
	{ 0.292372f, -0.151804f, -0.723481f },
	{ 0.289351f, -0.151284f, -0.726068f },
	{ 0.301561f, -0.135736f, -0.764483f },
	{ 0.297881f, -0.132884f, -0.766406f },
	{ 0.306557f, -0.135497f, -0.764257f },
	{ 0.310891f, -0.125729f, -0.760023f },
	{ 0.309197f, -0.119917f, -0.761495f },
	{ 0.303388f, -0.119605f, -0.758227f },
	{ 0.297771f, -0.122791f, -0.763435f },
	{ 0.301872f, -0.150324f, -0.719526f },
	{ 0.304886f, -0.149055f, -0.715715f },
	{ 0.310177f, -0.151324f, -0.717545f },
	{ 0.320981f, -0.125950f, -0.747169f },
	{ 0.312896f, -0.125285f, -0.749712f },
	{ 0.311630f, -0.136789f, -0.753057f },
	{ 0.315797f, -0.139699f, -0.750518f },
	{ 0.306792f, -0.134399f, -0.730828f },
	{ 0.302169f, -0.146628f, -0.727564f },
	{ 0.306548f, -0.143734f, -0.735631f },
	{ 0.324263f, -0.130789f, -0.749640f },
	{ 0.314801f, -0.134661f, -0.727879f },
	{ 0.314436f, -0.146257f, -0.723598f },
	{ 0.314172f, -0.145327f, -0.733579f },
	{ 0.309268f, -0.146854f, -0.715456f },
	{ 0.302656f, -0.145457f, -0.717591f },
	{ 0.306427f, -0.152672f, -0.718346f },
	{ 0.311185f, -0.133181f, -0.728606f },
	{ 0.311368f, -0.151417f, -0.725067f },
	{ 0.306695f, -0.151294f, -0.727288f },
	{ 0.317655f, -0.110213f, -0.840515f },
	{ 0.284117f, -0.124248f, -0.817410f },
	{ 0.276016f, -0.118938f, -0.788743f },
	{ 0.317511f, -0.122314f, -0.762489f },
	{ 0.323897f, -0.121223f, -0.768970f },
	{ 0.295138f, -0.130582f, -0.767337f },
	{ 0.281613f, -0.120242f, -0.774797f },
	{ 0.275584f, -0.118100f, -0.776654f },
	{ 0.281482f, -0.132057f, -0.776983f },
	{ 0.286002f, -0.133856f, -0.772681f },
	{ 0.292341f, -0.133855f, -0.770569f },
	{ 0.282188f, -0.128096f, -0.773884f },
	{ 0.313024f, -0.126808f, -0.761925f },
	{ 0.311650f, -0.131773f, -0.762828f },
	{ 0.296088f, -0.126205f, -0.765752f },
	{ 0.283354f, -0.120229f, -0.770142f },
	{ 0.289779f, -0.118327f, -0.765198f },
	{ 0.296540f, -0.120036f, -0.767366f },
	{ 0.290932f, -0.112848f, -0.777311f },
	{ 0.308220f, -0.114391f, -0.770962f },
	{ 0.300586f, -0.114261f, -0.776708f },
	{ 0.315448f, -0.119806f, -0.766643f },
	{ 0.325436f, -0.135164f, -0.764846f },
	{ 0.320857f, -0.138082f, -0.747450f },
	{ 0.319454f, -0.138714f, -0.764630f },
	{ 0.314591f, -0.137228f, -0.764503f },
	{ 0.318313f, -0.141537f, -0.782445f },
	{ 0.310196f, -0.132480f, -0.762938f },
	{ 0.310519f, -0.138883f, -0.771873f },
	{ 0.297287f, -0.135201f, -0.772882f },
	{ 0.292768f, -0.137480f, -0.788081f },
	{ 0.275523f, -0.132945f, -0.779982f },
	{ 0.341219f, -0.174504f, -0.766647f },
	{ 0.340911f, -0.170944f, -0.761943f },
	{ 0.342052f, -0.158917f, -0.771247f },
	{ 0.336621f, -0.165442f, -0.762127f },
	{ 0.340570f, -0.167189f, -0.761991f },
	{ 0.340471f, -0.143013f, -0.787925f },
	{ 0.336949f, -0.152807f, -0.777187f },
	{ 0.295940f, -0.141341f, -0.813753f },
	{ 0.283199f, -0.114634f, -0.788244f },
	{ 0.311013f, -0.112424f, -0.790214f },
	{ 0.324188f, -0.141577f, -0.781236f },
	{ 0.296050f, -0.117660f, -0.833302f },
	{ 0.330732f, -0.129624f, -0.777527f },
	{ 0.283993f, -0.115295f, -0.780373f },
	{ 0.331519f, -0.138266f, -0.784804f },
	{ 0.347032f, -0.159241f, -0.778042f },
	{ 0.346054f, -0.163326f, -0.782423f },
	{ 0.333676f, -0.144418f, -0.786856f },
	{ 0.346850f, -0.148004f, -0.799415f },
	{ 0.344898f, -0.142384f, -0.793508f },
	{ 0.334453f, -0.123765f, -0.797935f },
	{ 0.312441f, -0.144748f, -0.842135f },
	{ 0.306556f, -0.141607f, -0.832244f },
	{ 0.295095f, -0.140700f, -0.823479f },
	{ 0.328910f, -0.142835f, -0.785300f },
	{ 0.326414f, -0.117669f, -0.793353f },
	{ 0.308728f, -0.143767f, -0.819358f },
	{ 0.330460f, -0.116460f, -0.824422f },
	{ 0.330611f, -0.113746f, -0.836773f },
	{ 0.307403f, -0.112231f, -0.843671f },
	{ 0.300671f, -0.116030f, -0.845687f },
	{ 0.309722f, -0.139336f, -0.789561f },
	{ 0.307674f, -0.142863f, -0.805465f },
	{ 0.318604f, -0.148450f, -0.791782f },
	{ 0.317794f, -0.146030f, -0.829084f },
	{ 0.315277f, -0.149765f, -0.802877f },
	{ 0.337222f, -0.133050f, -0.792636f },
	{ 0.336345f, -0.137354f, -0.788851f },
	{ 0.322673f, -0.151738f, -0.807884f },
	{ 0.329450f, -0.149854f, -0.790201f },
	{ 0.328749f, -0.153341f, -0.795063f },
	{ 0.341829f, -0.153867f, -0.803177f },
	{ 0.332657f, -0.151763f, -0.809027f },
	{ 0.335876f, -0.142545f, -0.826931f },
	{ 0.340831f, -0.137746f, -0.833763f },
	{ 0.328782f, -0.146256f, -0.825238f },
	{ 0.331084f, -0.146653f, -0.836672f },
	{ 0.336938f, -0.146789f, -0.813953f },
	{ 0.338895f, -0.139028f, -0.824404f },
	{ 0.340519f, -0.141010f, -0.813976f },
	{ 0.336546f, -0.122780f, -0.823222f },
	{ 0.342079f, -0.135986f, -0.802350f },
	{ 0.339948f, -0.130262f, -0.822731f },
	{ 0.341321f, -0.125538f, -0.833659f },
	{ 0.298730f, -0.134609f, -0.846304f },
	{ 0.297214f, -0.124857f, -0.846757f }
};

GLuint indices_shizhiDown[][3] = {
	{ 106, 99, 136 },
	{ 125, 97, 116 },
	{ 96, 117, 97 },
	{ 90, 125, 134 },
	{ 99, 98, 138 },
	{ 137, 136, 99 },
	{ 140, 138, 126 },
	{ 139, 137, 141 },
	{ 135, 103, 136 },
	{ 135, 157, 103 },
	{ 135, 137, 155 },
	{ 134, 116, 117 },
	{ 97, 117, 116 },
	{ 90, 89, 125 },
	{ 98, 125, 126 },
	{ 126, 125, 89 },
	{ 138, 137, 99 },
	{ 126, 138, 98 },
	{ 89, 140, 126 },
	{ 155, 137, 139 },
	{ 136, 137, 135 },
	{ 137, 138, 141 },
	{ 138, 140, 141 },
	{ 125, 116, 134 }
};

// Thumb

GLfloat vertices_thumbDown[][3] = {
	{ 0.331095f, -0.164886f, -0.767095f },
	{ 0.333909f, -0.162131f, -0.765916f },
	{ 0.333419f, -0.152578f, -0.781370f },
	{ 0.331594f, -0.155330f, -0.786040f },
	{ 0.333363f, -0.162820f, -0.784735f },
	{ 0.333860f, -0.170519f, -0.763611f },
	{ 0.332261f, -0.169355f, -0.777165f },
	{ 0.288834f, -0.135694f, -0.822982f },
	{ 0.284613f, -0.129600f, -0.820453f },
	{ 0.336222f, -0.173942f, -0.773186f },
	{ 0.329950f, -0.168284f, -0.771319f },
	{ 0.336012f, -0.174246f, -0.765480f },
	{ 0.332429f, -0.156824f, -0.796480f },
	{ 0.340746f, -0.165930f, -0.785301f },
	{ 0.298418f, -0.135220f, -0.837379f },
	{ 0.293536f, -0.124100f, -0.836561f },
	{ 0.270343f, -0.142329f, -0.725608f },
	{ 0.272458f, -0.143735f, -0.723160f },
	{ 0.277564f, -0.145941f, -0.724083f },
	{ 0.284822f, -0.134667f, -0.735861f },
	{ 0.283746f, -0.120927f, -0.754985f },
	{ 0.290300f, -0.124436f, -0.753791f },
	{ 0.279230f, -0.131475f, -0.760580f },
	{ 0.283489f, -0.135102f, -0.759375f },
	{ 0.288587f, -0.134959f, -0.756074f },
	{ 0.279856f, -0.128802f, -0.736394f },
	{ 0.273210f, -0.137342f, -0.743294f },
	{ 0.279560f, -0.141697f, -0.743571f },
	{ 0.274518f, -0.130392f, -0.739224f },
	{ 0.278087f, -0.125551f, -0.755191f },
	{ 0.275801f, -0.140634f, -0.744102f },
	{ 0.281763f, -0.143147f, -0.729642f },
	{ 0.277682f, -0.142204f, -0.724350f },
	{ 0.269152f, -0.143957f, -0.728707f },
	{ 0.271609f, -0.148350f, -0.728574f },
	{ 0.284033f, -0.140395f, -0.741591f },
	{ 0.272018f, -0.144771f, -0.737009f },
	{ 0.280243f, -0.146893f, -0.731984f },
	{ 0.276737f, -0.147512f, -0.735182f },
	{ 0.276318f, -0.148385f, -0.726288f },
	{ 0.274527f, -0.130304f, -0.786737f },
	{ 0.260532f, -0.145476f, -0.740598f },
	{ 0.259597f, -0.141681f, -0.739937f },
	{ 0.263900f, -0.141731f, -0.738040f },
	{ 0.277233f, -0.131367f, -0.765346f },
	{ 0.276361f, -0.125247f, -0.760840f },
	{ 0.270837f, -0.121199f, -0.762187f },
	{ 0.268072f, -0.131735f, -0.769801f },
	{ 0.272642f, -0.133849f, -0.768177f },
	{ 0.269257f, -0.131357f, -0.747071f },
	{ 0.265493f, -0.128482f, -0.749799f },
	{ 0.264994f, -0.126678f, -0.765936f },
	{ 0.262479f, -0.135710f, -0.756714f },
	{ 0.265435f, -0.123708f, -0.762808f },
	{ 0.268426f, -0.141337f, -0.740802f },
	{ 0.258972f, -0.142610f, -0.745943f },
	{ 0.265629f, -0.146284f, -0.740693f },
	{ 0.271497f, -0.138202f, -0.755654f },
	{ 0.266721f, -0.138600f, -0.757513f },
	{ 0.270295f, -0.141469f, -0.745105f },
	{ 0.262008f, -0.145146f, -0.749000f },
	{ 0.268657f, -0.144388f, -0.749096f },
	{ 0.285662f, -0.150865f, -0.712748f },
	{ 0.289021f, -0.148454f, -0.712469f },
	{ 0.305323f, -0.134508f, -0.745384f },
	{ 0.305132f, -0.128328f, -0.744213f },
	{ 0.302130f, -0.123577f, -0.746559f },
	{ 0.295781f, -0.124080f, -0.749171f },
	{ 0.294746f, -0.133986f, -0.725017f },
	{ 0.287246f, -0.143133f, -0.732889f },
	{ 0.286415f, -0.136362f, -0.730009f },
	{ 0.290195f, -0.133505f, -0.725724f },
	{ 0.298538f, -0.137280f, -0.726992f },
	{ 0.294067f, -0.132395f, -0.755545f },
	{ 0.299650f, -0.138293f, -0.750174f },
	{ 0.295215f, -0.148114f, -0.719858f },
	{ 0.291622f, -0.152606f, -0.716179f },
	{ 0.282882f, -0.147274f, -0.715366f },
	{ 0.282242f, -0.149346f, -0.720596f },
	{ 0.283601f, -0.152340f, -0.716250f },
	{ 0.288492f, -0.154177f, -0.716890f },
	{ 0.297794f, -0.143003f, -0.730033f },
	{ 0.293724f, -0.145206f, -0.732613f },
	{ 0.284325f, -0.150899f, -0.723853f },
	{ 0.292372f, -0.151804f, -0.723481f },
	{ 0.289351f, -0.151284f, -0.726068f },
	{ 0.301561f, -0.135736f, -0.764483f },
	{ 0.297881f, -0.132884f, -0.766406f },
	{ 0.306557f, -0.135497f, -0.764257f },
	{ 0.310891f, -0.125729f, -0.760023f },
	{ 0.309197f, -0.119917f, -0.761495f },
	{ 0.303388f, -0.119605f, -0.758227f },
	{ 0.297771f, -0.122791f, -0.763435f },
	{ 0.301872f, -0.150324f, -0.719526f },
	{ 0.304886f, -0.149055f, -0.715715f },
	{ 0.310177f, -0.151324f, -0.717545f },
	{ 0.320981f, -0.125950f, -0.747169f },
	{ 0.312896f, -0.125285f, -0.749712f },
	{ 0.311630f, -0.136789f, -0.753057f },
	{ 0.315797f, -0.139699f, -0.750518f },
	{ 0.306792f, -0.134399f, -0.730828f },
	{ 0.302169f, -0.146628f, -0.727564f },
	{ 0.306548f, -0.143734f, -0.735631f },
	{ 0.324263f, -0.130789f, -0.749640f },
	{ 0.314801f, -0.134661f, -0.727879f },
	{ 0.314436f, -0.146257f, -0.723598f },
	{ 0.314172f, -0.145327f, -0.733579f },
	{ 0.309268f, -0.146854f, -0.715456f },
	{ 0.302656f, -0.145457f, -0.717591f },
	{ 0.306427f, -0.152672f, -0.718346f },
	{ 0.311185f, -0.133181f, -0.728606f },
	{ 0.311368f, -0.151417f, -0.725067f },
	{ 0.306695f, -0.151294f, -0.727288f },
	{ 0.317655f, -0.110213f, -0.840515f },
	{ 0.284117f, -0.124248f, -0.817410f },
	{ 0.276016f, -0.118938f, -0.788743f },
	{ 0.317511f, -0.122314f, -0.762489f },
	{ 0.323897f, -0.121223f, -0.768970f },
	{ 0.295138f, -0.130582f, -0.767337f },
	{ 0.281613f, -0.120242f, -0.774797f },
	{ 0.275584f, -0.118100f, -0.776654f },
	{ 0.281482f, -0.132057f, -0.776983f },
	{ 0.286002f, -0.133856f, -0.772681f },
	{ 0.292341f, -0.133855f, -0.770569f },
	{ 0.282188f, -0.128096f, -0.773884f },
	{ 0.313024f, -0.126808f, -0.761925f },
	{ 0.311650f, -0.131773f, -0.762828f },
	{ 0.296088f, -0.126205f, -0.765752f },
	{ 0.283354f, -0.120229f, -0.770142f },
	{ 0.289779f, -0.118327f, -0.765198f },
	{ 0.296540f, -0.120036f, -0.767366f },
	{ 0.290932f, -0.112848f, -0.777311f },
	{ 0.308220f, -0.114391f, -0.770962f },
	{ 0.300586f, -0.114261f, -0.776708f },
	{ 0.315448f, -0.119806f, -0.766643f },
	{ 0.325436f, -0.135164f, -0.764846f },
	{ 0.320857f, -0.138082f, -0.747450f },
	{ 0.319454f, -0.138714f, -0.764630f },
	{ 0.314591f, -0.137228f, -0.764503f },
	{ 0.318313f, -0.141537f, -0.782445f },
	{ 0.310196f, -0.132480f, -0.762938f },
	{ 0.310519f, -0.138883f, -0.771873f },
	{ 0.297287f, -0.135201f, -0.772882f },
	{ 0.292768f, -0.137480f, -0.788081f },
	{ 0.275523f, -0.132945f, -0.779982f },
	{ 0.341219f, -0.174504f, -0.766647f },
	{ 0.340911f, -0.170944f, -0.761943f },
	{ 0.342052f, -0.158917f, -0.771247f },
	{ 0.336621f, -0.165442f, -0.762127f },
	{ 0.340570f, -0.167189f, -0.761991f },
	{ 0.340471f, -0.143013f, -0.787925f },
	{ 0.336949f, -0.152807f, -0.777187f },
	{ 0.295940f, -0.141341f, -0.813753f },
	{ 0.283199f, -0.114634f, -0.788244f },
	{ 0.311013f, -0.112424f, -0.790214f },
	{ 0.324188f, -0.141577f, -0.781236f },
	{ 0.296050f, -0.117660f, -0.833302f },
	{ 0.330732f, -0.129624f, -0.777527f },
	{ 0.283993f, -0.115295f, -0.780373f },
	{ 0.331519f, -0.138266f, -0.784804f },
	{ 0.347032f, -0.159241f, -0.778042f },
	{ 0.346054f, -0.163326f, -0.782423f },
	{ 0.333676f, -0.144418f, -0.786856f },
	{ 0.346850f, -0.148004f, -0.799415f },
	{ 0.344898f, -0.142384f, -0.793508f },
	{ 0.334453f, -0.123765f, -0.797935f },
	{ 0.312441f, -0.144748f, -0.842135f },
	{ 0.306556f, -0.141607f, -0.832244f },
	{ 0.295095f, -0.140700f, -0.823479f },
	{ 0.328910f, -0.142835f, -0.785300f },
	{ 0.326414f, -0.117669f, -0.793353f },
	{ 0.308728f, -0.143767f, -0.819358f },
	{ 0.330460f, -0.116460f, -0.824422f },
	{ 0.330611f, -0.113746f, -0.836773f },
	{ 0.307403f, -0.112231f, -0.843671f },
	{ 0.300671f, -0.116030f, -0.845687f },
	{ 0.309722f, -0.139336f, -0.789561f },
	{ 0.307674f, -0.142863f, -0.805465f },
	{ 0.318604f, -0.148450f, -0.791782f },
	{ 0.317794f, -0.146030f, -0.829084f },
	{ 0.315277f, -0.149765f, -0.802877f },
	{ 0.337222f, -0.133050f, -0.792636f },
	{ 0.336345f, -0.137354f, -0.788851f },
	{ 0.322673f, -0.151738f, -0.807884f },
	{ 0.329450f, -0.149854f, -0.790201f },
	{ 0.328749f, -0.153341f, -0.795063f },
	{ 0.341829f, -0.153867f, -0.803177f },
	{ 0.332657f, -0.151763f, -0.809027f },
	{ 0.335876f, -0.142545f, -0.826931f },
	{ 0.340831f, -0.137746f, -0.833763f },
	{ 0.328782f, -0.146256f, -0.825238f },
	{ 0.331084f, -0.146653f, -0.836672f },
	{ 0.336938f, -0.146789f, -0.813953f },
	{ 0.338895f, -0.139028f, -0.824404f },
	{ 0.340519f, -0.141010f, -0.813976f },
	{ 0.336546f, -0.122780f, -0.823222f },
	{ 0.342079f, -0.135986f, -0.802350f },
	{ 0.339948f, -0.130262f, -0.822731f },
	{ 0.341321f, -0.125538f, -0.833659f },
	{ 0.298730f, -0.134609f, -0.846304f },
	{ 0.297214f, -0.124857f, -0.846757f }
};

GLuint indices_thumbDown[][3] = {
	{ 1, 148, 151 },
	{ 10, 3, 4 },
	{ 10, 4, 6 },
	{ 148, 150, 151 },
	{ 2, 1, 151 },
	{ 161, 13, 186 },
	{ 151, 162, 2 },
	{ 150, 147, 164 },
	{ 184, 2, 162 },
	{ 2, 184, 3 },
	{ 169, 162, 159 },
	{ 162, 182, 159 },
	{ 3, 184, 185 },
	{ 13, 12, 187 },
	{ 185, 12, 3 },
	{ 12, 183, 187 },
	{ 181, 150, 164 },
	{ 181, 182, 150 },
	{ 164, 196, 181 },
	{ 163, 186, 194 },
	{ 186, 192, 194 },
	{ 163, 196, 164 },
	{ 10, 0, 2 },
	{ 2, 3, 10 },
	{ 3, 12, 4 },
	{ 4, 13, 6 },
	{ 150, 148, 147 },
	{ 0, 1, 2 },
	{ 162, 151, 150 },
	{ 164, 147, 160 },
	{ 163, 160, 161 },
	{ 161, 186, 163 },
	{ 164, 160, 163 },
	{ 150, 182, 162 },
	{ 169, 184, 162 },
	{ 13, 4, 12 },
	{ 186, 13, 187 },
	{ 187, 192, 186 },
	{ 12, 185, 183 },
	{ 196, 165, 181 },
	{ 194, 196, 163 }
};

GLfloat vertices_thumbUp[][3] = {
	{ 0.331095f, -0.164886f, -0.767095f },
	{ 0.333909f, -0.162131f, -0.765916f },
	{ 0.333419f, -0.152578f, -0.781370f },
	{ 0.331594f, -0.155330f, -0.786040f },
	{ 0.333363f, -0.162820f, -0.784735f },
	{ 0.333860f, -0.170519f, -0.763611f },
	{ 0.332261f, -0.169355f, -0.777165f },
	{ 0.288834f, -0.135694f, -0.822982f },
	{ 0.284613f, -0.129600f, -0.820453f },
	{ 0.336222f, -0.173942f, -0.773186f },
	{ 0.329950f, -0.168284f, -0.771319f },
	{ 0.336012f, -0.174246f, -0.765480f },
	{ 0.332429f, -0.156824f, -0.796480f },
	{ 0.340746f, -0.165930f, -0.785301f },
	{ 0.298418f, -0.135220f, -0.837379f },
	{ 0.293536f, -0.124100f, -0.836561f },
	{ 0.270343f, -0.142329f, -0.725608f },
	{ 0.272458f, -0.143735f, -0.723160f },
	{ 0.277564f, -0.145941f, -0.724083f },
	{ 0.284822f, -0.134667f, -0.735861f },
	{ 0.283746f, -0.120927f, -0.754985f },
	{ 0.290300f, -0.124436f, -0.753791f },
	{ 0.279230f, -0.131475f, -0.760580f },
	{ 0.283489f, -0.135102f, -0.759375f },
	{ 0.288587f, -0.134959f, -0.756074f },
	{ 0.279856f, -0.128802f, -0.736394f },
	{ 0.273210f, -0.137342f, -0.743294f },
	{ 0.279560f, -0.141697f, -0.743571f },
	{ 0.274518f, -0.130392f, -0.739224f },
	{ 0.278087f, -0.125551f, -0.755191f },
	{ 0.275801f, -0.140634f, -0.744102f },
	{ 0.281763f, -0.143147f, -0.729642f },
	{ 0.277682f, -0.142204f, -0.724350f },
	{ 0.269152f, -0.143957f, -0.728707f },
	{ 0.271609f, -0.148350f, -0.728574f },
	{ 0.284033f, -0.140395f, -0.741591f },
	{ 0.272018f, -0.144771f, -0.737009f },
	{ 0.280243f, -0.146893f, -0.731984f },
	{ 0.276737f, -0.147512f, -0.735182f },
	{ 0.276318f, -0.148385f, -0.726288f },
	{ 0.274527f, -0.130304f, -0.786737f },
	{ 0.260532f, -0.145476f, -0.740598f },
	{ 0.259597f, -0.141681f, -0.739937f },
	{ 0.263900f, -0.141731f, -0.738040f },
	{ 0.277233f, -0.131367f, -0.765346f },
	{ 0.276361f, -0.125247f, -0.760840f },
	{ 0.270837f, -0.121199f, -0.762187f },
	{ 0.268072f, -0.131735f, -0.769801f },
	{ 0.272642f, -0.133849f, -0.768177f },
	{ 0.269257f, -0.131357f, -0.747071f },
	{ 0.265493f, -0.128482f, -0.749799f },
	{ 0.264994f, -0.126678f, -0.765936f },
	{ 0.262479f, -0.135710f, -0.756714f },
	{ 0.265435f, -0.123708f, -0.762808f },
	{ 0.268426f, -0.141337f, -0.740802f },
	{ 0.258972f, -0.142610f, -0.745943f },
	{ 0.265629f, -0.146284f, -0.740693f },
	{ 0.271497f, -0.138202f, -0.755654f },
	{ 0.266721f, -0.138600f, -0.757513f },
	{ 0.270295f, -0.141469f, -0.745105f },
	{ 0.262008f, -0.145146f, -0.749000f },
	{ 0.268657f, -0.144388f, -0.749096f },
	{ 0.285662f, -0.150865f, -0.712748f },
	{ 0.289021f, -0.148454f, -0.712469f },
	{ 0.305323f, -0.134508f, -0.745384f },
	{ 0.305132f, -0.128328f, -0.744213f },
	{ 0.302130f, -0.123577f, -0.746559f },
	{ 0.295781f, -0.124080f, -0.749171f },
	{ 0.294746f, -0.133986f, -0.725017f },
	{ 0.287246f, -0.143133f, -0.732889f },
	{ 0.286415f, -0.136362f, -0.730009f },
	{ 0.290195f, -0.133505f, -0.725724f },
	{ 0.298538f, -0.137280f, -0.726992f },
	{ 0.294067f, -0.132395f, -0.755545f },
	{ 0.299650f, -0.138293f, -0.750174f },
	{ 0.295215f, -0.148114f, -0.719858f },
	{ 0.291622f, -0.152606f, -0.716179f },
	{ 0.282882f, -0.147274f, -0.715366f },
	{ 0.282242f, -0.149346f, -0.720596f },
	{ 0.283601f, -0.152340f, -0.716250f },
	{ 0.288492f, -0.154177f, -0.716890f },
	{ 0.297794f, -0.143003f, -0.730033f },
	{ 0.293724f, -0.145206f, -0.732613f },
	{ 0.284325f, -0.150899f, -0.723853f },
	{ 0.292372f, -0.151804f, -0.723481f },
	{ 0.289351f, -0.151284f, -0.726068f },
	{ 0.301561f, -0.135736f, -0.764483f },
	{ 0.297881f, -0.132884f, -0.766406f },
	{ 0.306557f, -0.135497f, -0.764257f },
	{ 0.310891f, -0.125729f, -0.760023f },
	{ 0.309197f, -0.119917f, -0.761495f },
	{ 0.303388f, -0.119605f, -0.758227f },
	{ 0.297771f, -0.122791f, -0.763435f },
	{ 0.301872f, -0.150324f, -0.719526f },
	{ 0.304886f, -0.149055f, -0.715715f },
	{ 0.310177f, -0.151324f, -0.717545f },
	{ 0.320981f, -0.125950f, -0.747169f },
	{ 0.312896f, -0.125285f, -0.749712f },
	{ 0.311630f, -0.136789f, -0.753057f },
	{ 0.315797f, -0.139699f, -0.750518f },
	{ 0.306792f, -0.134399f, -0.730828f },
	{ 0.302169f, -0.146628f, -0.727564f },
	{ 0.306548f, -0.143734f, -0.735631f },
	{ 0.324263f, -0.130789f, -0.749640f },
	{ 0.314801f, -0.134661f, -0.727879f },
	{ 0.314436f, -0.146257f, -0.723598f },
	{ 0.314172f, -0.145327f, -0.733579f },
	{ 0.309268f, -0.146854f, -0.715456f },
	{ 0.302656f, -0.145457f, -0.717591f },
	{ 0.306427f, -0.152672f, -0.718346f },
	{ 0.311185f, -0.133181f, -0.728606f },
	{ 0.311368f, -0.151417f, -0.725067f },
	{ 0.306695f, -0.151294f, -0.727288f },
	{ 0.317655f, -0.110213f, -0.840515f },
	{ 0.284117f, -0.124248f, -0.817410f },
	{ 0.276016f, -0.118938f, -0.788743f },
	{ 0.317511f, -0.122314f, -0.762489f },
	{ 0.323897f, -0.121223f, -0.768970f },
	{ 0.295138f, -0.130582f, -0.767337f },
	{ 0.281613f, -0.120242f, -0.774797f },
	{ 0.275584f, -0.118100f, -0.776654f },
	{ 0.281482f, -0.132057f, -0.776983f },
	{ 0.286002f, -0.133856f, -0.772681f },
	{ 0.292341f, -0.133855f, -0.770569f },
	{ 0.282188f, -0.128096f, -0.773884f },
	{ 0.313024f, -0.126808f, -0.761925f },
	{ 0.311650f, -0.131773f, -0.762828f },
	{ 0.296088f, -0.126205f, -0.765752f },
	{ 0.283354f, -0.120229f, -0.770142f },
	{ 0.289779f, -0.118327f, -0.765198f },
	{ 0.296540f, -0.120036f, -0.767366f },
	{ 0.290932f, -0.112848f, -0.777311f },
	{ 0.308220f, -0.114391f, -0.770962f },
	{ 0.300586f, -0.114261f, -0.776708f },
	{ 0.315448f, -0.119806f, -0.766643f },
	{ 0.325436f, -0.135164f, -0.764846f },
	{ 0.320857f, -0.138082f, -0.747450f },
	{ 0.319454f, -0.138714f, -0.764630f },
	{ 0.314591f, -0.137228f, -0.764503f },
	{ 0.318313f, -0.141537f, -0.782445f },
	{ 0.310196f, -0.132480f, -0.762938f },
	{ 0.310519f, -0.138883f, -0.771873f },
	{ 0.297287f, -0.135201f, -0.772882f },
	{ 0.292768f, -0.137480f, -0.788081f },
	{ 0.275523f, -0.132945f, -0.779982f },
	{ 0.341219f, -0.174504f, -0.766647f },
	{ 0.340911f, -0.170944f, -0.761943f },
	{ 0.342052f, -0.158917f, -0.771247f },
	{ 0.336621f, -0.165442f, -0.762127f },
	{ 0.340570f, -0.167189f, -0.761991f },
	{ 0.340471f, -0.143013f, -0.787925f },
	{ 0.336949f, -0.152807f, -0.777187f },
	{ 0.295940f, -0.141341f, -0.813753f },
	{ 0.283199f, -0.114634f, -0.788244f },
	{ 0.311013f, -0.112424f, -0.790214f },
	{ 0.324188f, -0.141577f, -0.781236f },
	{ 0.296050f, -0.117660f, -0.833302f },
	{ 0.330732f, -0.129624f, -0.777527f },
	{ 0.283993f, -0.115295f, -0.780373f },
	{ 0.331519f, -0.138266f, -0.784804f },
	{ 0.347032f, -0.159241f, -0.778042f },
	{ 0.346054f, -0.163326f, -0.782423f },
	{ 0.333676f, -0.144418f, -0.786856f },
	{ 0.346850f, -0.148004f, -0.799415f },
	{ 0.344898f, -0.142384f, -0.793508f },
	{ 0.334453f, -0.123765f, -0.797935f },
	{ 0.312441f, -0.144748f, -0.842135f },
	{ 0.306556f, -0.141607f, -0.832244f },
	{ 0.295095f, -0.140700f, -0.823479f },
	{ 0.328910f, -0.142835f, -0.785300f },
	{ 0.326414f, -0.117669f, -0.793353f },
	{ 0.308728f, -0.143767f, -0.819358f },
	{ 0.330460f, -0.116460f, -0.824422f },
	{ 0.330611f, -0.113746f, -0.836773f },
	{ 0.307403f, -0.112231f, -0.843671f },
	{ 0.300671f, -0.116030f, -0.845687f },
	{ 0.309722f, -0.139336f, -0.789561f },
	{ 0.307674f, -0.142863f, -0.805465f },
	{ 0.318604f, -0.148450f, -0.791782f },
	{ 0.317794f, -0.146030f, -0.829084f },
	{ 0.315277f, -0.149765f, -0.802877f },
	{ 0.337222f, -0.133050f, -0.792636f },
	{ 0.336345f, -0.137354f, -0.788851f },
	{ 0.322673f, -0.151738f, -0.807884f },
	{ 0.329450f, -0.149854f, -0.790201f },
	{ 0.328749f, -0.153341f, -0.795063f },
	{ 0.341829f, -0.153867f, -0.803177f },
	{ 0.332657f, -0.151763f, -0.809027f },
	{ 0.335876f, -0.142545f, -0.826931f },
	{ 0.340831f, -0.137746f, -0.833763f },
	{ 0.328782f, -0.146256f, -0.825238f },
	{ 0.331084f, -0.146653f, -0.836672f },
	{ 0.336938f, -0.146789f, -0.813953f },
	{ 0.338895f, -0.139028f, -0.824404f },
	{ 0.340519f, -0.141010f, -0.813976f },
	{ 0.336546f, -0.122780f, -0.823222f },
	{ 0.342079f, -0.135986f, -0.802350f },
	{ 0.339948f, -0.130262f, -0.822731f },
	{ 0.341321f, -0.125538f, -0.833659f },
	{ 0.298730f, -0.134609f, -0.846304f },
	{ 0.297214f, -0.124857f, -0.846757f }
};

GLuint indices_thumbUp[][3] = {
	{ 5, 148, 0 },
	{ 1, 148, 151 },
	{ 10, 9, 11 },
	{ 10, 3, 4 },
	{ 10, 4, 6 },
	{ 145, 161, 160 },
	{ 11, 145, 146 },
	{ 11, 9, 145 },
	{ 146, 5, 11 },
	{ 148, 150, 151 },
	{ 2, 1, 151 },
	{ 147, 146, 160 },
	{ 5, 0, 10 },
	{ 5, 10, 11 },
	{ 10, 0, 2 },
	{ 2, 3, 10 },
	{ 160, 146, 145 },
	{ 13, 145, 9 },
	{ 4, 13, 6 },
	{ 13, 9, 6 },
	{ 145, 13, 161 },
	{ 148, 149, 147 },
	{ 1, 0, 148 },
	{ 149, 148, 146 },
	{ 146, 148, 5 },
	{ 150, 148, 147 },
	{ 0, 1, 2 },
	{ 149, 146, 147 },
	{ 9, 10, 6 }
};

// WuMingZhi

GLfloat vertices_wumingzhiUp[][3] = {
	{ 0.331095f, -0.164886f, -0.767095f },
	{ 0.333909f, -0.162131f, -0.765916f },
	{ 0.333419f, -0.152578f, -0.781370f },
	{ 0.331594f, -0.155330f, -0.786040f },
	{ 0.333363f, -0.162820f, -0.784735f },
	{ 0.333860f, -0.170519f, -0.763611f },
	{ 0.332261f, -0.169355f, -0.777165f },
	{ 0.288834f, -0.135694f, -0.822982f },
	{ 0.284613f, -0.129600f, -0.820453f },
	{ 0.336222f, -0.173942f, -0.773186f },
	{ 0.329950f, -0.168284f, -0.771319f },
	{ 0.336012f, -0.174246f, -0.765480f },
	{ 0.332429f, -0.156824f, -0.796480f },
	{ 0.340746f, -0.165930f, -0.785301f },
	{ 0.298418f, -0.135220f, -0.837379f },
	{ 0.293536f, -0.124100f, -0.836561f },
	{ 0.270343f, -0.142329f, -0.725608f },
	{ 0.272458f, -0.143735f, -0.723160f },
	{ 0.277564f, -0.145941f, -0.724083f },
	{ 0.284822f, -0.134667f, -0.735861f },
	{ 0.283746f, -0.120927f, -0.754985f },
	{ 0.290300f, -0.124436f, -0.753791f },
	{ 0.279230f, -0.131475f, -0.760580f },
	{ 0.283489f, -0.135102f, -0.759375f },
	{ 0.288587f, -0.134959f, -0.756074f },
	{ 0.279856f, -0.128802f, -0.736394f },
	{ 0.273210f, -0.137342f, -0.743294f },
	{ 0.279560f, -0.141697f, -0.743571f },
	{ 0.274518f, -0.130392f, -0.739224f },
	{ 0.278087f, -0.125551f, -0.755191f },
	{ 0.275801f, -0.140634f, -0.744102f },
	{ 0.281763f, -0.143147f, -0.729642f },
	{ 0.277682f, -0.142204f, -0.724350f },
	{ 0.269152f, -0.143957f, -0.728707f },
	{ 0.271609f, -0.148350f, -0.728574f },
	{ 0.284033f, -0.140395f, -0.741591f },
	{ 0.272018f, -0.144771f, -0.737009f },
	{ 0.280243f, -0.146893f, -0.731984f },
	{ 0.276737f, -0.147512f, -0.735182f },
	{ 0.276318f, -0.148385f, -0.726288f },
	{ 0.274527f, -0.130304f, -0.786737f },
	{ 0.260532f, -0.145476f, -0.740598f },
	{ 0.259597f, -0.141681f, -0.739937f },
	{ 0.263900f, -0.141731f, -0.738040f },
	{ 0.277233f, -0.131367f, -0.765346f },
	{ 0.276361f, -0.125247f, -0.760840f },
	{ 0.270837f, -0.121199f, -0.762187f },
	{ 0.268072f, -0.131735f, -0.769801f },
	{ 0.272642f, -0.133849f, -0.768177f },
	{ 0.269257f, -0.131357f, -0.747071f },
	{ 0.265493f, -0.128482f, -0.749799f },
	{ 0.264994f, -0.126678f, -0.765936f },
	{ 0.262479f, -0.135710f, -0.756714f },
	{ 0.265435f, -0.123708f, -0.762808f },
	{ 0.268426f, -0.141337f, -0.740802f },
	{ 0.258972f, -0.142610f, -0.745943f },
	{ 0.265629f, -0.146284f, -0.740693f },
	{ 0.271497f, -0.138202f, -0.755654f },
	{ 0.266721f, -0.138600f, -0.757513f },
	{ 0.270295f, -0.141469f, -0.745105f },
	{ 0.262008f, -0.145146f, -0.749000f },
	{ 0.268657f, -0.144388f, -0.749096f },
	{ 0.285662f, -0.150865f, -0.712748f },
	{ 0.289021f, -0.148454f, -0.712469f },
	{ 0.305323f, -0.134508f, -0.745384f },
	{ 0.305132f, -0.128328f, -0.744213f },
	{ 0.302130f, -0.123577f, -0.746559f },
	{ 0.295781f, -0.124080f, -0.749171f },
	{ 0.294746f, -0.133986f, -0.725017f },
	{ 0.287246f, -0.143133f, -0.732889f },
	{ 0.286415f, -0.136362f, -0.730009f },
	{ 0.290195f, -0.133505f, -0.725724f },
	{ 0.298538f, -0.137280f, -0.726992f },
	{ 0.294067f, -0.132395f, -0.755545f },
	{ 0.299650f, -0.138293f, -0.750174f },
	{ 0.295215f, -0.148114f, -0.719858f },
	{ 0.291622f, -0.152606f, -0.716179f },
	{ 0.282882f, -0.147274f, -0.715366f },
	{ 0.282242f, -0.149346f, -0.720596f },
	{ 0.283601f, -0.152340f, -0.716250f },
	{ 0.288492f, -0.154177f, -0.716890f },
	{ 0.297794f, -0.143003f, -0.730033f },
	{ 0.293724f, -0.145206f, -0.732613f },
	{ 0.284325f, -0.150899f, -0.723853f },
	{ 0.292372f, -0.151804f, -0.723481f },
	{ 0.289351f, -0.151284f, -0.726068f },
	{ 0.301561f, -0.135736f, -0.764483f },
	{ 0.297881f, -0.132884f, -0.766406f },
	{ 0.306557f, -0.135497f, -0.764257f },
	{ 0.310891f, -0.125729f, -0.760023f },
	{ 0.309197f, -0.119917f, -0.761495f },
	{ 0.303388f, -0.119605f, -0.758227f },
	{ 0.297771f, -0.122791f, -0.763435f },
	{ 0.301872f, -0.150324f, -0.719526f },
	{ 0.304886f, -0.149055f, -0.715715f },
	{ 0.310177f, -0.151324f, -0.717545f },
	{ 0.320981f, -0.125950f, -0.747169f },
	{ 0.312896f, -0.125285f, -0.749712f },
	{ 0.311630f, -0.136789f, -0.753057f },
	{ 0.315797f, -0.139699f, -0.750518f },
	{ 0.306792f, -0.134399f, -0.730828f },
	{ 0.302169f, -0.146628f, -0.727564f },
	{ 0.306548f, -0.143734f, -0.735631f },
	{ 0.324263f, -0.130789f, -0.749640f },
	{ 0.314801f, -0.134661f, -0.727879f },
	{ 0.314436f, -0.146257f, -0.723598f },
	{ 0.314172f, -0.145327f, -0.733579f },
	{ 0.309268f, -0.146854f, -0.715456f },
	{ 0.302656f, -0.145457f, -0.717591f },
	{ 0.306427f, -0.152672f, -0.718346f },
	{ 0.311185f, -0.133181f, -0.728606f },
	{ 0.311368f, -0.151417f, -0.725067f },
	{ 0.306695f, -0.151294f, -0.727288f },
	{ 0.317655f, -0.110213f, -0.840515f },
	{ 0.284117f, -0.124248f, -0.817410f },
	{ 0.276016f, -0.118938f, -0.788743f },
	{ 0.317511f, -0.122314f, -0.762489f },
	{ 0.323897f, -0.121223f, -0.768970f },
	{ 0.295138f, -0.130582f, -0.767337f },
	{ 0.281613f, -0.120242f, -0.774797f },
	{ 0.275584f, -0.118100f, -0.776654f },
	{ 0.281482f, -0.132057f, -0.776983f },
	{ 0.286002f, -0.133856f, -0.772681f },
	{ 0.292341f, -0.133855f, -0.770569f },
	{ 0.282188f, -0.128096f, -0.773884f },
	{ 0.313024f, -0.126808f, -0.761925f },
	{ 0.311650f, -0.131773f, -0.762828f },
	{ 0.296088f, -0.126205f, -0.765752f },
	{ 0.283354f, -0.120229f, -0.770142f },
	{ 0.289779f, -0.118327f, -0.765198f },
	{ 0.296540f, -0.120036f, -0.767366f },
	{ 0.290932f, -0.112848f, -0.777311f },
	{ 0.308220f, -0.114391f, -0.770962f },
	{ 0.300586f, -0.114261f, -0.776708f },
	{ 0.315448f, -0.119806f, -0.766643f },
	{ 0.325436f, -0.135164f, -0.764846f },
	{ 0.320857f, -0.138082f, -0.747450f },
	{ 0.319454f, -0.138714f, -0.764630f },
	{ 0.314591f, -0.137228f, -0.764503f },
	{ 0.318313f, -0.141537f, -0.782445f },
	{ 0.310196f, -0.132480f, -0.762938f },
	{ 0.310519f, -0.138883f, -0.771873f },
	{ 0.297287f, -0.135201f, -0.772882f },
	{ 0.292768f, -0.137480f, -0.788081f },
	{ 0.275523f, -0.132945f, -0.779982f },
	{ 0.341219f, -0.174504f, -0.766647f },
	{ 0.340911f, -0.170944f, -0.761943f },
	{ 0.342052f, -0.158917f, -0.771247f },
	{ 0.336621f, -0.165442f, -0.762127f },
	{ 0.340570f, -0.167189f, -0.761991f },
	{ 0.340471f, -0.143013f, -0.787925f },
	{ 0.336949f, -0.152807f, -0.777187f },
	{ 0.295940f, -0.141341f, -0.813753f },
	{ 0.283199f, -0.114634f, -0.788244f },
	{ 0.311013f, -0.112424f, -0.790214f },
	{ 0.324188f, -0.141577f, -0.781236f },
	{ 0.296050f, -0.117660f, -0.833302f },
	{ 0.330732f, -0.129624f, -0.777527f },
	{ 0.283993f, -0.115295f, -0.780373f },
	{ 0.331519f, -0.138266f, -0.784804f },
	{ 0.347032f, -0.159241f, -0.778042f },
	{ 0.346054f, -0.163326f, -0.782423f },
	{ 0.333676f, -0.144418f, -0.786856f },
	{ 0.346850f, -0.148004f, -0.799415f },
	{ 0.344898f, -0.142384f, -0.793508f },
	{ 0.334453f, -0.123765f, -0.797935f },
	{ 0.312441f, -0.144748f, -0.842135f },
	{ 0.306556f, -0.141607f, -0.832244f },
	{ 0.295095f, -0.140700f, -0.823479f },
	{ 0.328910f, -0.142835f, -0.785300f },
	{ 0.326414f, -0.117669f, -0.793353f },
	{ 0.308728f, -0.143767f, -0.819358f },
	{ 0.330460f, -0.116460f, -0.824422f },
	{ 0.330611f, -0.113746f, -0.836773f },
	{ 0.307403f, -0.112231f, -0.843671f },
	{ 0.300671f, -0.116030f, -0.845687f },
	{ 0.309722f, -0.139336f, -0.789561f },
	{ 0.307674f, -0.142863f, -0.805465f },
	{ 0.318604f, -0.148450f, -0.791782f },
	{ 0.317794f, -0.146030f, -0.829084f },
	{ 0.315277f, -0.149765f, -0.802877f },
	{ 0.337222f, -0.133050f, -0.792636f },
	{ 0.336345f, -0.137354f, -0.788851f },
	{ 0.322673f, -0.151738f, -0.807884f },
	{ 0.329450f, -0.149854f, -0.790201f },
	{ 0.328749f, -0.153341f, -0.795063f },
	{ 0.341829f, -0.153867f, -0.803177f },
	{ 0.332657f, -0.151763f, -0.809027f },
	{ 0.335876f, -0.142545f, -0.826931f },
	{ 0.340831f, -0.137746f, -0.833763f },
	{ 0.328782f, -0.146256f, -0.825238f },
	{ 0.331084f, -0.146653f, -0.836672f },
	{ 0.336938f, -0.146789f, -0.813953f },
	{ 0.338895f, -0.139028f, -0.824404f },
	{ 0.340519f, -0.141010f, -0.813976f },
	{ 0.336546f, -0.122780f, -0.823222f },
	{ 0.342079f, -0.135986f, -0.802350f },
	{ 0.339948f, -0.130262f, -0.822731f },
	{ 0.341321f, -0.125538f, -0.833659f },
	{ 0.298730f, -0.134609f, -0.846304f },
	{ 0.297214f, -0.124857f, -0.846757f }
};

GLuint indices_wumingzhiUp[][3] = {
	{ 17, 16, 33 },
	{ 27, 36, 30 },
	{ 38, 36, 27 },
	{ 28, 29, 33 },
	{ 30, 23, 27 },
	{ 23, 30, 22 },
	{ 31, 32, 18 },
	{ 33, 34, 17 },
	{ 34, 39, 17 },
	{ 39, 18, 17 },
	{ 35, 27, 24 },
	{ 31, 35, 19 },
	{ 35, 37, 38 },
	{ 26, 33, 29 },
	{ 32, 25, 17 },
	{ 39, 37, 18 },
	{ 25, 28, 16 },
	{ 38, 34, 36 },
	{ 37, 39, 38 },
	{ 32, 31, 19 },
	{ 16, 17, 25 },
	{ 32, 17, 18 },
	{ 24, 118, 19 },
	{ 36, 26, 30 },
	{ 22, 30, 26 },
	{ 27, 23, 24 },
	{ 24, 19, 35 },
	{ 21, 25, 19 },
	{ 38, 27, 35 },
	{ 33, 36, 34 },
	{ 28, 33, 16 },
	{ 33, 26, 36 },
	{ 31, 18, 37 },
	{ 19, 25, 32 },
	{ 38, 39, 34 },
	{ 31, 37, 35 }
};

GLfloat vertices_wumingzhiDown[][3] = {
	{ 0.331095f, -0.164886f, -0.767095f },
	{ 0.333909f, -0.162131f, -0.765916f },
	{ 0.333419f, -0.152578f, -0.781370f },
	{ 0.331594f, -0.155330f, -0.786040f },
	{ 0.333363f, -0.162820f, -0.784735f },
	{ 0.333860f, -0.170519f, -0.763611f },
	{ 0.332261f, -0.169355f, -0.777165f },
	{ 0.288834f, -0.135694f, -0.822982f },
	{ 0.284613f, -0.129600f, -0.820453f },
	{ 0.336222f, -0.173942f, -0.773186f },
	{ 0.329950f, -0.168284f, -0.771319f },
	{ 0.336012f, -0.174246f, -0.765480f },
	{ 0.332429f, -0.156824f, -0.796480f },
	{ 0.340746f, -0.165930f, -0.785301f },
	{ 0.298418f, -0.135220f, -0.837379f },
	{ 0.293536f, -0.124100f, -0.836561f },
	{ 0.270343f, -0.142329f, -0.725608f },
	{ 0.272458f, -0.143735f, -0.723160f },
	{ 0.277564f, -0.145941f, -0.724083f },
	{ 0.284822f, -0.134667f, -0.735861f },
	{ 0.283746f, -0.120927f, -0.754985f },
	{ 0.290300f, -0.124436f, -0.753791f },
	{ 0.279230f, -0.131475f, -0.760580f },
	{ 0.283489f, -0.135102f, -0.759375f },
	{ 0.288587f, -0.134959f, -0.756074f },
	{ 0.279856f, -0.128802f, -0.736394f },
	{ 0.273210f, -0.137342f, -0.743294f },
	{ 0.279560f, -0.141697f, -0.743571f },
	{ 0.274518f, -0.130392f, -0.739224f },
	{ 0.278087f, -0.125551f, -0.755191f },
	{ 0.275801f, -0.140634f, -0.744102f },
	{ 0.281763f, -0.143147f, -0.729642f },
	{ 0.277682f, -0.142204f, -0.724350f },
	{ 0.269152f, -0.143957f, -0.728707f },
	{ 0.271609f, -0.148350f, -0.728574f },
	{ 0.284033f, -0.140395f, -0.741591f },
	{ 0.272018f, -0.144771f, -0.737009f },
	{ 0.280243f, -0.146893f, -0.731984f },
	{ 0.276737f, -0.147512f, -0.735182f },
	{ 0.276318f, -0.148385f, -0.726288f },
	{ 0.274527f, -0.130304f, -0.786737f },
	{ 0.260532f, -0.145476f, -0.740598f },
	{ 0.259597f, -0.141681f, -0.739937f },
	{ 0.263900f, -0.141731f, -0.738040f },
	{ 0.277233f, -0.131367f, -0.765346f },
	{ 0.276361f, -0.125247f, -0.760840f },
	{ 0.270837f, -0.121199f, -0.762187f },
	{ 0.268072f, -0.131735f, -0.769801f },
	{ 0.272642f, -0.133849f, -0.768177f },
	{ 0.269257f, -0.131357f, -0.747071f },
	{ 0.265493f, -0.128482f, -0.749799f },
	{ 0.264994f, -0.126678f, -0.765936f },
	{ 0.262479f, -0.135710f, -0.756714f },
	{ 0.265435f, -0.123708f, -0.762808f },
	{ 0.268426f, -0.141337f, -0.740802f },
	{ 0.258972f, -0.142610f, -0.745943f },
	{ 0.265629f, -0.146284f, -0.740693f },
	{ 0.271497f, -0.138202f, -0.755654f },
	{ 0.266721f, -0.138600f, -0.757513f },
	{ 0.270295f, -0.141469f, -0.745105f },
	{ 0.262008f, -0.145146f, -0.749000f },
	{ 0.268657f, -0.144388f, -0.749096f },
	{ 0.285662f, -0.150865f, -0.712748f },
	{ 0.289021f, -0.148454f, -0.712469f },
	{ 0.305323f, -0.134508f, -0.745384f },
	{ 0.305132f, -0.128328f, -0.744213f },
	{ 0.302130f, -0.123577f, -0.746559f },
	{ 0.295781f, -0.124080f, -0.749171f },
	{ 0.294746f, -0.133986f, -0.725017f },
	{ 0.287246f, -0.143133f, -0.732889f },
	{ 0.286415f, -0.136362f, -0.730009f },
	{ 0.290195f, -0.133505f, -0.725724f },
	{ 0.298538f, -0.137280f, -0.726992f },
	{ 0.294067f, -0.132395f, -0.755545f },
	{ 0.299650f, -0.138293f, -0.750174f },
	{ 0.295215f, -0.148114f, -0.719858f },
	{ 0.291622f, -0.152606f, -0.716179f },
	{ 0.282882f, -0.147274f, -0.715366f },
	{ 0.282242f, -0.149346f, -0.720596f },
	{ 0.283601f, -0.152340f, -0.716250f },
	{ 0.288492f, -0.154177f, -0.716890f },
	{ 0.297794f, -0.143003f, -0.730033f },
	{ 0.293724f, -0.145206f, -0.732613f },
	{ 0.284325f, -0.150899f, -0.723853f },
	{ 0.292372f, -0.151804f, -0.723481f },
	{ 0.289351f, -0.151284f, -0.726068f },
	{ 0.301561f, -0.135736f, -0.764483f },
	{ 0.297881f, -0.132884f, -0.766406f },
	{ 0.306557f, -0.135497f, -0.764257f },
	{ 0.310891f, -0.125729f, -0.760023f },
	{ 0.309197f, -0.119917f, -0.761495f },
	{ 0.303388f, -0.119605f, -0.758227f },
	{ 0.297771f, -0.122791f, -0.763435f },
	{ 0.301872f, -0.150324f, -0.719526f },
	{ 0.304886f, -0.149055f, -0.715715f },
	{ 0.310177f, -0.151324f, -0.717545f },
	{ 0.320981f, -0.125950f, -0.747169f },
	{ 0.312896f, -0.125285f, -0.749712f },
	{ 0.311630f, -0.136789f, -0.753057f },
	{ 0.315797f, -0.139699f, -0.750518f },
	{ 0.306792f, -0.134399f, -0.730828f },
	{ 0.302169f, -0.146628f, -0.727564f },
	{ 0.306548f, -0.143734f, -0.735631f },
	{ 0.324263f, -0.130789f, -0.749640f },
	{ 0.314801f, -0.134661f, -0.727879f },
	{ 0.314436f, -0.146257f, -0.723598f },
	{ 0.314172f, -0.145327f, -0.733579f },
	{ 0.309268f, -0.146854f, -0.715456f },
	{ 0.302656f, -0.145457f, -0.717591f },
	{ 0.306427f, -0.152672f, -0.718346f },
	{ 0.311185f, -0.133181f, -0.728606f },
	{ 0.311368f, -0.151417f, -0.725067f },
	{ 0.306695f, -0.151294f, -0.727288f },
	{ 0.317655f, -0.110213f, -0.840515f },
	{ 0.284117f, -0.124248f, -0.817410f },
	{ 0.276016f, -0.118938f, -0.788743f },
	{ 0.317511f, -0.122314f, -0.762489f },
	{ 0.323897f, -0.121223f, -0.768970f },
	{ 0.295138f, -0.130582f, -0.767337f },
	{ 0.281613f, -0.120242f, -0.774797f },
	{ 0.275584f, -0.118100f, -0.776654f },
	{ 0.281482f, -0.132057f, -0.776983f },
	{ 0.286002f, -0.133856f, -0.772681f },
	{ 0.292341f, -0.133855f, -0.770569f },
	{ 0.282188f, -0.128096f, -0.773884f },
	{ 0.313024f, -0.126808f, -0.761925f },
	{ 0.311650f, -0.131773f, -0.762828f },
	{ 0.296088f, -0.126205f, -0.765752f },
	{ 0.283354f, -0.120229f, -0.770142f },
	{ 0.289779f, -0.118327f, -0.765198f },
	{ 0.296540f, -0.120036f, -0.767366f },
	{ 0.290932f, -0.112848f, -0.777311f },
	{ 0.308220f, -0.114391f, -0.770962f },
	{ 0.300586f, -0.114261f, -0.776708f },
	{ 0.315448f, -0.119806f, -0.766643f },
	{ 0.325436f, -0.135164f, -0.764846f },
	{ 0.320857f, -0.138082f, -0.747450f },
	{ 0.319454f, -0.138714f, -0.764630f },
	{ 0.314591f, -0.137228f, -0.764503f },
	{ 0.318313f, -0.141537f, -0.782445f },
	{ 0.310196f, -0.132480f, -0.762938f },
	{ 0.310519f, -0.138883f, -0.771873f },
	{ 0.297287f, -0.135201f, -0.772882f },
	{ 0.292768f, -0.137480f, -0.788081f },
	{ 0.275523f, -0.132945f, -0.779982f },
	{ 0.341219f, -0.174504f, -0.766647f },
	{ 0.340911f, -0.170944f, -0.761943f },
	{ 0.342052f, -0.158917f, -0.771247f },
	{ 0.336621f, -0.165442f, -0.762127f },
	{ 0.340570f, -0.167189f, -0.761991f },
	{ 0.340471f, -0.143013f, -0.787925f },
	{ 0.336949f, -0.152807f, -0.777187f },
	{ 0.295940f, -0.141341f, -0.813753f },
	{ 0.283199f, -0.114634f, -0.788244f },
	{ 0.311013f, -0.112424f, -0.790214f },
	{ 0.324188f, -0.141577f, -0.781236f },
	{ 0.296050f, -0.117660f, -0.833302f },
	{ 0.330732f, -0.129624f, -0.777527f },
	{ 0.283993f, -0.115295f, -0.780373f },
	{ 0.331519f, -0.138266f, -0.784804f },
	{ 0.347032f, -0.159241f, -0.778042f },
	{ 0.346054f, -0.163326f, -0.782423f },
	{ 0.333676f, -0.144418f, -0.786856f },
	{ 0.346850f, -0.148004f, -0.799415f },
	{ 0.344898f, -0.142384f, -0.793508f },
	{ 0.334453f, -0.123765f, -0.797935f },
	{ 0.312441f, -0.144748f, -0.842135f },
	{ 0.306556f, -0.141607f, -0.832244f },
	{ 0.295095f, -0.140700f, -0.823479f },
	{ 0.328910f, -0.142835f, -0.785300f },
	{ 0.326414f, -0.117669f, -0.793353f },
	{ 0.308728f, -0.143767f, -0.819358f },
	{ 0.330460f, -0.116460f, -0.824422f },
	{ 0.330611f, -0.113746f, -0.836773f },
	{ 0.307403f, -0.112231f, -0.843671f },
	{ 0.300671f, -0.116030f, -0.845687f },
	{ 0.309722f, -0.139336f, -0.789561f },
	{ 0.307674f, -0.142863f, -0.805465f },
	{ 0.318604f, -0.148450f, -0.791782f },
	{ 0.317794f, -0.146030f, -0.829084f },
	{ 0.315277f, -0.149765f, -0.802877f },
	{ 0.337222f, -0.133050f, -0.792636f },
	{ 0.336345f, -0.137354f, -0.788851f },
	{ 0.322673f, -0.151738f, -0.807884f },
	{ 0.329450f, -0.149854f, -0.790201f },
	{ 0.328749f, -0.153341f, -0.795063f },
	{ 0.341829f, -0.153867f, -0.803177f },
	{ 0.332657f, -0.151763f, -0.809027f },
	{ 0.335876f, -0.142545f, -0.826931f },
	{ 0.340831f, -0.137746f, -0.833763f },
	{ 0.328782f, -0.146256f, -0.825238f },
	{ 0.331084f, -0.146653f, -0.836672f },
	{ 0.336938f, -0.146789f, -0.813953f },
	{ 0.338895f, -0.139028f, -0.824404f },
	{ 0.340519f, -0.141010f, -0.813976f },
	{ 0.336546f, -0.122780f, -0.823222f },
	{ 0.342079f, -0.135986f, -0.802350f },
	{ 0.339948f, -0.130262f, -0.822731f },
	{ 0.341321f, -0.125538f, -0.833659f },
	{ 0.298730f, -0.134609f, -0.846304f },
	{ 0.297214f, -0.124857f, -0.846757f }
};

GLuint indices_wumingzhiDown[][3] = {
	{ 25, 21, 20 },
	{ 20, 29, 28 },
	{ 29, 128, 26 },
	{ 30, 23, 27 },
	{ 23, 30, 22 },
	{ 25, 20, 28 },
	{ 35, 27, 24 },
	{ 21, 19, 127 },
	{ 124, 22, 128 },
	{ 23, 123, 24 },
	{ 21, 127, 130 },
	{ 129, 20, 21 },
	{ 129, 128, 20 },
	{ 24, 118, 19 },
	{ 22, 30, 26 },
	{ 26, 128, 22 },
	{ 27, 23, 24 },
	{ 24, 19, 35 },
	{ 21, 25, 19 },
	{ 19, 118, 127 },
	{ 24, 123, 118 },
	{ 124, 122, 22 },
	{ 23, 22, 122 },
	{ 23, 122, 123 },
	{ 29, 20, 128 },
	{ 129, 21, 130 }
};

// XiaoZhi

GLfloat vertices_xiaozhiDown[][3] = {
	{ 0.331095f, -0.164886f, -0.767095f },
	{ 0.333909f, -0.162131f, -0.765916f },
	{ 0.333419f, -0.152578f, -0.781370f },
	{ 0.331594f, -0.155330f, -0.786040f },
	{ 0.333363f, -0.162820f, -0.784735f },
	{ 0.333860f, -0.170519f, -0.763611f },
	{ 0.332261f, -0.169355f, -0.777165f },
	{ 0.288834f, -0.135694f, -0.822982f },
	{ 0.284613f, -0.129600f, -0.820453f },
	{ 0.336222f, -0.173942f, -0.773186f },
	{ 0.329950f, -0.168284f, -0.771319f },
	{ 0.336012f, -0.174246f, -0.765480f },
	{ 0.332429f, -0.156824f, -0.796480f },
	{ 0.340746f, -0.165930f, -0.785301f },
	{ 0.298418f, -0.135220f, -0.837379f },
	{ 0.293536f, -0.124100f, -0.836561f },
	{ 0.270343f, -0.142329f, -0.725608f },
	{ 0.272458f, -0.143735f, -0.723160f },
	{ 0.277564f, -0.145941f, -0.724083f },
	{ 0.284822f, -0.134667f, -0.735861f },
	{ 0.283746f, -0.120927f, -0.754985f },
	{ 0.290300f, -0.124436f, -0.753791f },
	{ 0.279230f, -0.131475f, -0.760580f },
	{ 0.283489f, -0.135102f, -0.759375f },
	{ 0.288587f, -0.134959f, -0.756074f },
	{ 0.279856f, -0.128802f, -0.736394f },
	{ 0.273210f, -0.137342f, -0.743294f },
	{ 0.279560f, -0.141697f, -0.743571f },
	{ 0.274518f, -0.130392f, -0.739224f },
	{ 0.278087f, -0.125551f, -0.755191f },
	{ 0.275801f, -0.140634f, -0.744102f },
	{ 0.281763f, -0.143147f, -0.729642f },
	{ 0.277682f, -0.142204f, -0.724350f },
	{ 0.269152f, -0.143957f, -0.728707f },
	{ 0.271609f, -0.148350f, -0.728574f },
	{ 0.284033f, -0.140395f, -0.741591f },
	{ 0.272018f, -0.144771f, -0.737009f },
	{ 0.280243f, -0.146893f, -0.731984f },
	{ 0.276737f, -0.147512f, -0.735182f },
	{ 0.276318f, -0.148385f, -0.726288f },
	{ 0.274527f, -0.130304f, -0.786737f },
	{ 0.260532f, -0.145476f, -0.740598f },
	{ 0.259597f, -0.141681f, -0.739937f },
	{ 0.263900f, -0.141731f, -0.738040f },
	{ 0.277233f, -0.131367f, -0.765346f },
	{ 0.276361f, -0.125247f, -0.760840f },
	{ 0.270837f, -0.121199f, -0.762187f },
	{ 0.268072f, -0.131735f, -0.769801f },
	{ 0.272642f, -0.133849f, -0.768177f },
	{ 0.269257f, -0.131357f, -0.747071f },
	{ 0.265493f, -0.128482f, -0.749799f },
	{ 0.264994f, -0.126678f, -0.765936f },
	{ 0.262479f, -0.135710f, -0.756714f },
	{ 0.265435f, -0.123708f, -0.762808f },
	{ 0.268426f, -0.141337f, -0.740802f },
	{ 0.258972f, -0.142610f, -0.745943f },
	{ 0.265629f, -0.146284f, -0.740693f },
	{ 0.271497f, -0.138202f, -0.755654f },
	{ 0.266721f, -0.138600f, -0.757513f },
	{ 0.270295f, -0.141469f, -0.745105f },
	{ 0.262008f, -0.145146f, -0.749000f },
	{ 0.268657f, -0.144388f, -0.749096f },
	{ 0.285662f, -0.150865f, -0.712748f },
	{ 0.289021f, -0.148454f, -0.712469f },
	{ 0.305323f, -0.134508f, -0.745384f },
	{ 0.305132f, -0.128328f, -0.744213f },
	{ 0.302130f, -0.123577f, -0.746559f },
	{ 0.295781f, -0.124080f, -0.749171f },
	{ 0.294746f, -0.133986f, -0.725017f },
	{ 0.287246f, -0.143133f, -0.732889f },
	{ 0.286415f, -0.136362f, -0.730009f },
	{ 0.290195f, -0.133505f, -0.725724f },
	{ 0.298538f, -0.137280f, -0.726992f },
	{ 0.294067f, -0.132395f, -0.755545f },
	{ 0.299650f, -0.138293f, -0.750174f },
	{ 0.295215f, -0.148114f, -0.719858f },
	{ 0.291622f, -0.152606f, -0.716179f },
	{ 0.282882f, -0.147274f, -0.715366f },
	{ 0.282242f, -0.149346f, -0.720596f },
	{ 0.283601f, -0.152340f, -0.716250f },
	{ 0.288492f, -0.154177f, -0.716890f },
	{ 0.297794f, -0.143003f, -0.730033f },
	{ 0.293724f, -0.145206f, -0.732613f },
	{ 0.284325f, -0.150899f, -0.723853f },
	{ 0.292372f, -0.151804f, -0.723481f },
	{ 0.289351f, -0.151284f, -0.726068f },
	{ 0.301561f, -0.135736f, -0.764483f },
	{ 0.297881f, -0.132884f, -0.766406f },
	{ 0.306557f, -0.135497f, -0.764257f },
	{ 0.310891f, -0.125729f, -0.760023f },
	{ 0.309197f, -0.119917f, -0.761495f },
	{ 0.303388f, -0.119605f, -0.758227f },
	{ 0.297771f, -0.122791f, -0.763435f },
	{ 0.301872f, -0.150324f, -0.719526f },
	{ 0.304886f, -0.149055f, -0.715715f },
	{ 0.310177f, -0.151324f, -0.717545f },
	{ 0.320981f, -0.125950f, -0.747169f },
	{ 0.312896f, -0.125285f, -0.749712f },
	{ 0.311630f, -0.136789f, -0.753057f },
	{ 0.315797f, -0.139699f, -0.750518f },
	{ 0.306792f, -0.134399f, -0.730828f },
	{ 0.302169f, -0.146628f, -0.727564f },
	{ 0.306548f, -0.143734f, -0.735631f },
	{ 0.324263f, -0.130789f, -0.749640f },
	{ 0.314801f, -0.134661f, -0.727879f },
	{ 0.314436f, -0.146257f, -0.723598f },
	{ 0.314172f, -0.145327f, -0.733579f },
	{ 0.309268f, -0.146854f, -0.715456f },
	{ 0.302656f, -0.145457f, -0.717591f },
	{ 0.306427f, -0.152672f, -0.718346f },
	{ 0.311185f, -0.133181f, -0.728606f },
	{ 0.311368f, -0.151417f, -0.725067f },
	{ 0.306695f, -0.151294f, -0.727288f },
	{ 0.317655f, -0.110213f, -0.840515f },
	{ 0.284117f, -0.124248f, -0.817410f },
	{ 0.276016f, -0.118938f, -0.788743f },
	{ 0.317511f, -0.122314f, -0.762489f },
	{ 0.323897f, -0.121223f, -0.768970f },
	{ 0.295138f, -0.130582f, -0.767337f },
	{ 0.281613f, -0.120242f, -0.774797f },
	{ 0.275584f, -0.118100f, -0.776654f },
	{ 0.281482f, -0.132057f, -0.776983f },
	{ 0.286002f, -0.133856f, -0.772681f },
	{ 0.292341f, -0.133855f, -0.770569f },
	{ 0.282188f, -0.128096f, -0.773884f },
	{ 0.313024f, -0.126808f, -0.761925f },
	{ 0.311650f, -0.131773f, -0.762828f },
	{ 0.296088f, -0.126205f, -0.765752f },
	{ 0.283354f, -0.120229f, -0.770142f },
	{ 0.289779f, -0.118327f, -0.765198f },
	{ 0.296540f, -0.120036f, -0.767366f },
	{ 0.290932f, -0.112848f, -0.777311f },
	{ 0.308220f, -0.114391f, -0.770962f },
	{ 0.300586f, -0.114261f, -0.776708f },
	{ 0.315448f, -0.119806f, -0.766643f },
	{ 0.325436f, -0.135164f, -0.764846f },
	{ 0.320857f, -0.138082f, -0.747450f },
	{ 0.319454f, -0.138714f, -0.764630f },
	{ 0.314591f, -0.137228f, -0.764503f },
	{ 0.318313f, -0.141537f, -0.782445f },
	{ 0.310196f, -0.132480f, -0.762938f },
	{ 0.310519f, -0.138883f, -0.771873f },
	{ 0.297287f, -0.135201f, -0.772882f },
	{ 0.292768f, -0.137480f, -0.788081f },
	{ 0.275523f, -0.132945f, -0.779982f },
	{ 0.341219f, -0.174504f, -0.766647f },
	{ 0.340911f, -0.170944f, -0.761943f },
	{ 0.342052f, -0.158917f, -0.771247f },
	{ 0.336621f, -0.165442f, -0.762127f },
	{ 0.340570f, -0.167189f, -0.761991f },
	{ 0.340471f, -0.143013f, -0.787925f },
	{ 0.336949f, -0.152807f, -0.777187f },
	{ 0.295940f, -0.141341f, -0.813753f },
	{ 0.283199f, -0.114634f, -0.788244f },
	{ 0.311013f, -0.112424f, -0.790214f },
	{ 0.324188f, -0.141577f, -0.781236f },
	{ 0.296050f, -0.117660f, -0.833302f },
	{ 0.330732f, -0.129624f, -0.777527f },
	{ 0.283993f, -0.115295f, -0.780373f },
	{ 0.331519f, -0.138266f, -0.784804f },
	{ 0.347032f, -0.159241f, -0.778042f },
	{ 0.346054f, -0.163326f, -0.782423f },
	{ 0.333676f, -0.144418f, -0.786856f },
	{ 0.346850f, -0.148004f, -0.799415f },
	{ 0.344898f, -0.142384f, -0.793508f },
	{ 0.334453f, -0.123765f, -0.797935f },
	{ 0.312441f, -0.144748f, -0.842135f },
	{ 0.306556f, -0.141607f, -0.832244f },
	{ 0.295095f, -0.140700f, -0.823479f },
	{ 0.328910f, -0.142835f, -0.785300f },
	{ 0.326414f, -0.117669f, -0.793353f },
	{ 0.308728f, -0.143767f, -0.819358f },
	{ 0.330460f, -0.116460f, -0.824422f },
	{ 0.330611f, -0.113746f, -0.836773f },
	{ 0.307403f, -0.112231f, -0.843671f },
	{ 0.300671f, -0.116030f, -0.845687f },
	{ 0.309722f, -0.139336f, -0.789561f },
	{ 0.307674f, -0.142863f, -0.805465f },
	{ 0.318604f, -0.148450f, -0.791782f },
	{ 0.317794f, -0.146030f, -0.829084f },
	{ 0.315277f, -0.149765f, -0.802877f },
	{ 0.337222f, -0.133050f, -0.792636f },
	{ 0.336345f, -0.137354f, -0.788851f },
	{ 0.322673f, -0.151738f, -0.807884f },
	{ 0.329450f, -0.149854f, -0.790201f },
	{ 0.328749f, -0.153341f, -0.795063f },
	{ 0.341829f, -0.153867f, -0.803177f },
	{ 0.332657f, -0.151763f, -0.809027f },
	{ 0.335876f, -0.142545f, -0.826931f },
	{ 0.340831f, -0.137746f, -0.833763f },
	{ 0.328782f, -0.146256f, -0.825238f },
	{ 0.331084f, -0.146653f, -0.836672f },
	{ 0.336938f, -0.146789f, -0.813953f },
	{ 0.338895f, -0.139028f, -0.824404f },
	{ 0.340519f, -0.141010f, -0.813976f },
	{ 0.336546f, -0.122780f, -0.823222f },
	{ 0.342079f, -0.135986f, -0.802350f },
	{ 0.339948f, -0.130262f, -0.822731f },
	{ 0.341321f, -0.125538f, -0.833659f },
	{ 0.298730f, -0.134609f, -0.846304f },
	{ 0.297214f, -0.124857f, -0.846757f }
};

GLuint indices_xiaozhiDown[][3] = {
	{ 53, 46, 120 },
	{ 47, 144, 48 },
	{ 53, 120, 115 },
	{ 124, 119, 45 },
	{ 158, 120, 119 },
	{ 47, 51, 40 },
	{ 124, 45, 44 },
	{ 47, 40, 144 },
	{ 124, 44, 121 },
	{ 48, 144, 121 },
	{ 48, 121, 44 },
	{ 51, 53, 115 },
	{ 119, 120, 46 },
	{ 119, 46, 45 }
};

GLfloat vertices_xiaozhiUp[][3] = {
	{ 0.331095f, -0.164886f, -0.767095f },
	{ 0.333909f, -0.162131f, -0.765916f },
	{ 0.333419f, -0.152578f, -0.781370f },
	{ 0.331594f, -0.155330f, -0.786040f },
	{ 0.333363f, -0.162820f, -0.784735f },
	{ 0.333860f, -0.170519f, -0.763611f },
	{ 0.332261f, -0.169355f, -0.777165f },
	{ 0.288834f, -0.135694f, -0.822982f },
	{ 0.284613f, -0.129600f, -0.820453f },
	{ 0.336222f, -0.173942f, -0.773186f },
	{ 0.329950f, -0.168284f, -0.771319f },
	{ 0.336012f, -0.174246f, -0.765480f },
	{ 0.332429f, -0.156824f, -0.796480f },
	{ 0.340746f, -0.165930f, -0.785301f },
	{ 0.298418f, -0.135220f, -0.837379f },
	{ 0.293536f, -0.124100f, -0.836561f },
	{ 0.270343f, -0.142329f, -0.725608f },
	{ 0.272458f, -0.143735f, -0.723160f },
	{ 0.277564f, -0.145941f, -0.724083f },
	{ 0.284822f, -0.134667f, -0.735861f },
	{ 0.283746f, -0.120927f, -0.754985f },
	{ 0.290300f, -0.124436f, -0.753791f },
	{ 0.279230f, -0.131475f, -0.760580f },
	{ 0.283489f, -0.135102f, -0.759375f },
	{ 0.288587f, -0.134959f, -0.756074f },
	{ 0.279856f, -0.128802f, -0.736394f },
	{ 0.273210f, -0.137342f, -0.743294f },
	{ 0.279560f, -0.141697f, -0.743571f },
	{ 0.274518f, -0.130392f, -0.739224f },
	{ 0.278087f, -0.125551f, -0.755191f },
	{ 0.275801f, -0.140634f, -0.744102f },
	{ 0.281763f, -0.143147f, -0.729642f },
	{ 0.277682f, -0.142204f, -0.724350f },
	{ 0.269152f, -0.143957f, -0.728707f },
	{ 0.271609f, -0.148350f, -0.728574f },
	{ 0.284033f, -0.140395f, -0.741591f },
	{ 0.272018f, -0.144771f, -0.737009f },
	{ 0.280243f, -0.146893f, -0.731984f },
	{ 0.276737f, -0.147512f, -0.735182f },
	{ 0.276318f, -0.148385f, -0.726288f },
	{ 0.274527f, -0.130304f, -0.786737f },
	{ 0.260532f, -0.145476f, -0.740598f },
	{ 0.259597f, -0.141681f, -0.739937f },
	{ 0.263900f, -0.141731f, -0.738040f },
	{ 0.277233f, -0.131367f, -0.765346f },
	{ 0.276361f, -0.125247f, -0.760840f },
	{ 0.270837f, -0.121199f, -0.762187f },
	{ 0.268072f, -0.131735f, -0.769801f },
	{ 0.272642f, -0.133849f, -0.768177f },
	{ 0.269257f, -0.131357f, -0.747071f },
	{ 0.265493f, -0.128482f, -0.749799f },
	{ 0.264994f, -0.126678f, -0.765936f },
	{ 0.262479f, -0.135710f, -0.756714f },
	{ 0.265435f, -0.123708f, -0.762808f },
	{ 0.268426f, -0.141337f, -0.740802f },
	{ 0.258972f, -0.142610f, -0.745943f },
	{ 0.265629f, -0.146284f, -0.740693f },
	{ 0.271497f, -0.138202f, -0.755654f },
	{ 0.266721f, -0.138600f, -0.757513f },
	{ 0.270295f, -0.141469f, -0.745105f },
	{ 0.262008f, -0.145146f, -0.749000f },
	{ 0.268657f, -0.144388f, -0.749096f },
	{ 0.285662f, -0.150865f, -0.712748f },
	{ 0.289021f, -0.148454f, -0.712469f },
	{ 0.305323f, -0.134508f, -0.745384f },
	{ 0.305132f, -0.128328f, -0.744213f },
	{ 0.302130f, -0.123577f, -0.746559f },
	{ 0.295781f, -0.124080f, -0.749171f },
	{ 0.294746f, -0.133986f, -0.725017f },
	{ 0.287246f, -0.143133f, -0.732889f },
	{ 0.286415f, -0.136362f, -0.730009f },
	{ 0.290195f, -0.133505f, -0.725724f },
	{ 0.298538f, -0.137280f, -0.726992f },
	{ 0.294067f, -0.132395f, -0.755545f },
	{ 0.299650f, -0.138293f, -0.750174f },
	{ 0.295215f, -0.148114f, -0.719858f },
	{ 0.291622f, -0.152606f, -0.716179f },
	{ 0.282882f, -0.147274f, -0.715366f },
	{ 0.282242f, -0.149346f, -0.720596f },
	{ 0.283601f, -0.152340f, -0.716250f },
	{ 0.288492f, -0.154177f, -0.716890f },
	{ 0.297794f, -0.143003f, -0.730033f },
	{ 0.293724f, -0.145206f, -0.732613f },
	{ 0.284325f, -0.150899f, -0.723853f },
	{ 0.292372f, -0.151804f, -0.723481f },
	{ 0.289351f, -0.151284f, -0.726068f },
	{ 0.301561f, -0.135736f, -0.764483f },
	{ 0.297881f, -0.132884f, -0.766406f },
	{ 0.306557f, -0.135497f, -0.764257f },
	{ 0.310891f, -0.125729f, -0.760023f },
	{ 0.309197f, -0.119917f, -0.761495f },
	{ 0.303388f, -0.119605f, -0.758227f },
	{ 0.297771f, -0.122791f, -0.763435f },
	{ 0.301872f, -0.150324f, -0.719526f },
	{ 0.304886f, -0.149055f, -0.715715f },
	{ 0.310177f, -0.151324f, -0.717545f },
	{ 0.320981f, -0.125950f, -0.747169f },
	{ 0.312896f, -0.125285f, -0.749712f },
	{ 0.311630f, -0.136789f, -0.753057f },
	{ 0.315797f, -0.139699f, -0.750518f },
	{ 0.306792f, -0.134399f, -0.730828f },
	{ 0.302169f, -0.146628f, -0.727564f },
	{ 0.306548f, -0.143734f, -0.735631f },
	{ 0.324263f, -0.130789f, -0.749640f },
	{ 0.314801f, -0.134661f, -0.727879f },
	{ 0.314436f, -0.146257f, -0.723598f },
	{ 0.314172f, -0.145327f, -0.733579f },
	{ 0.309268f, -0.146854f, -0.715456f },
	{ 0.302656f, -0.145457f, -0.717591f },
	{ 0.306427f, -0.152672f, -0.718346f },
	{ 0.311185f, -0.133181f, -0.728606f },
	{ 0.311368f, -0.151417f, -0.725067f },
	{ 0.306695f, -0.151294f, -0.727288f },
	{ 0.317655f, -0.110213f, -0.840515f },
	{ 0.284117f, -0.124248f, -0.817410f },
	{ 0.276016f, -0.118938f, -0.788743f },
	{ 0.317511f, -0.122314f, -0.762489f },
	{ 0.323897f, -0.121223f, -0.768970f },
	{ 0.295138f, -0.130582f, -0.767337f },
	{ 0.281613f, -0.120242f, -0.774797f },
	{ 0.275584f, -0.118100f, -0.776654f },
	{ 0.281482f, -0.132057f, -0.776983f },
	{ 0.286002f, -0.133856f, -0.772681f },
	{ 0.292341f, -0.133855f, -0.770569f },
	{ 0.282188f, -0.128096f, -0.773884f },
	{ 0.313024f, -0.126808f, -0.761925f },
	{ 0.311650f, -0.131773f, -0.762828f },
	{ 0.296088f, -0.126205f, -0.765752f },
	{ 0.283354f, -0.120229f, -0.770142f },
	{ 0.289779f, -0.118327f, -0.765198f },
	{ 0.296540f, -0.120036f, -0.767366f },
	{ 0.290932f, -0.112848f, -0.777311f },
	{ 0.308220f, -0.114391f, -0.770962f },
	{ 0.300586f, -0.114261f, -0.776708f },
	{ 0.315448f, -0.119806f, -0.766643f },
	{ 0.325436f, -0.135164f, -0.764846f },
	{ 0.320857f, -0.138082f, -0.747450f },
	{ 0.319454f, -0.138714f, -0.764630f },
	{ 0.314591f, -0.137228f, -0.764503f },
	{ 0.318313f, -0.141537f, -0.782445f },
	{ 0.310196f, -0.132480f, -0.762938f },
	{ 0.310519f, -0.138883f, -0.771873f },
	{ 0.297287f, -0.135201f, -0.772882f },
	{ 0.292768f, -0.137480f, -0.788081f },
	{ 0.275523f, -0.132945f, -0.779982f },
	{ 0.341219f, -0.174504f, -0.766647f },
	{ 0.340911f, -0.170944f, -0.761943f },
	{ 0.342052f, -0.158917f, -0.771247f },
	{ 0.336621f, -0.165442f, -0.762127f },
	{ 0.340570f, -0.167189f, -0.761991f },
	{ 0.340471f, -0.143013f, -0.787925f },
	{ 0.336949f, -0.152807f, -0.777187f },
	{ 0.295940f, -0.141341f, -0.813753f },
	{ 0.283199f, -0.114634f, -0.788244f },
	{ 0.311013f, -0.112424f, -0.790214f },
	{ 0.324188f, -0.141577f, -0.781236f },
	{ 0.296050f, -0.117660f, -0.833302f },
	{ 0.330732f, -0.129624f, -0.777527f },
	{ 0.283993f, -0.115295f, -0.780373f },
	{ 0.331519f, -0.138266f, -0.784804f },
	{ 0.347032f, -0.159241f, -0.778042f },
	{ 0.346054f, -0.163326f, -0.782423f },
	{ 0.333676f, -0.144418f, -0.786856f },
	{ 0.346850f, -0.148004f, -0.799415f },
	{ 0.344898f, -0.142384f, -0.793508f },
	{ 0.334453f, -0.123765f, -0.797935f },
	{ 0.312441f, -0.144748f, -0.842135f },
	{ 0.306556f, -0.141607f, -0.832244f },
	{ 0.295095f, -0.140700f, -0.823479f },
	{ 0.328910f, -0.142835f, -0.785300f },
	{ 0.326414f, -0.117669f, -0.793353f },
	{ 0.308728f, -0.143767f, -0.819358f },
	{ 0.330460f, -0.116460f, -0.824422f },
	{ 0.330611f, -0.113746f, -0.836773f },
	{ 0.307403f, -0.112231f, -0.843671f },
	{ 0.300671f, -0.116030f, -0.845687f },
	{ 0.309722f, -0.139336f, -0.789561f },
	{ 0.307674f, -0.142863f, -0.805465f },
	{ 0.318604f, -0.148450f, -0.791782f },
	{ 0.317794f, -0.146030f, -0.829084f },
	{ 0.315277f, -0.149765f, -0.802877f },
	{ 0.337222f, -0.133050f, -0.792636f },
	{ 0.336345f, -0.137354f, -0.788851f },
	{ 0.322673f, -0.151738f, -0.807884f },
	{ 0.329450f, -0.149854f, -0.790201f },
	{ 0.328749f, -0.153341f, -0.795063f },
	{ 0.341829f, -0.153867f, -0.803177f },
	{ 0.332657f, -0.151763f, -0.809027f },
	{ 0.335876f, -0.142545f, -0.826931f },
	{ 0.340831f, -0.137746f, -0.833763f },
	{ 0.328782f, -0.146256f, -0.825238f },
	{ 0.331084f, -0.146653f, -0.836672f },
	{ 0.336938f, -0.146789f, -0.813953f },
	{ 0.338895f, -0.139028f, -0.824404f },
	{ 0.340519f, -0.141010f, -0.813976f },
	{ 0.336546f, -0.122780f, -0.823222f },
	{ 0.342079f, -0.135986f, -0.802350f },
	{ 0.339948f, -0.130262f, -0.822731f },
	{ 0.341321f, -0.125538f, -0.833659f },
	{ 0.298730f, -0.134609f, -0.846304f },
	{ 0.297214f, -0.124857f, -0.846757f }
};

GLuint indices_xiaozhiUp[][3] = {
	{ 42, 41, 43 },
	{ 43, 41, 56 },
	{ 60, 58, 61 },
	{ 53, 52, 55 },
	{ 50, 46, 53 },
	{ 51, 47, 52 },
	{ 57, 48, 44 },
	{ 43, 54, 49 },
	{ 42, 43, 49 },
	{ 56, 41, 60 },
	{ 52, 47, 58 },
	{ 47, 48, 58 },
	{ 44, 59, 57 },
	{ 44, 45, 59 },
	{ 55, 52, 60 },
	{ 42, 53, 55 },
	{ 54, 56, 59 },
	{ 50, 53, 42 },
	{ 60, 61, 56 },
	{ 45, 49, 54 },
	{ 61, 57, 59 },
	{ 56, 54, 43 },
	{ 60, 52, 58 },
	{ 51, 52, 53 },
	{ 46, 49, 45 },
	{ 55, 41, 42 },
	{ 49, 46, 50 },
	{ 59, 45, 54 },
	{ 48, 57, 58 },
	{ 61, 58, 57 },
	{ 55, 60, 41 },
	{ 56, 61, 59 },
	{ 50, 42, 49 }
};

// ZhongZhi

GLfloat vertices_zhongzhiUp[][3] = {
	{ 0.331095f, -0.164886f, -0.767095f },
	{ 0.333909f, -0.162131f, -0.765916f },
	{ 0.333419f, -0.152578f, -0.781370f },
	{ 0.331594f, -0.155330f, -0.786040f },
	{ 0.333363f, -0.162820f, -0.784735f },
	{ 0.333860f, -0.170519f, -0.763611f },
	{ 0.332261f, -0.169355f, -0.777165f },
	{ 0.288834f, -0.135694f, -0.822982f },
	{ 0.284613f, -0.129600f, -0.820453f },
	{ 0.336222f, -0.173942f, -0.773186f },
	{ 0.329950f, -0.168284f, -0.771319f },
	{ 0.336012f, -0.174246f, -0.765480f },
	{ 0.332429f, -0.156824f, -0.796480f },
	{ 0.340746f, -0.165930f, -0.785301f },
	{ 0.298418f, -0.135220f, -0.837379f },
	{ 0.293536f, -0.124100f, -0.836561f },
	{ 0.270343f, -0.142329f, -0.725608f },
	{ 0.272458f, -0.143735f, -0.723160f },
	{ 0.277564f, -0.145941f, -0.724083f },
	{ 0.284822f, -0.134667f, -0.735861f },
	{ 0.283746f, -0.120927f, -0.754985f },
	{ 0.290300f, -0.124436f, -0.753791f },
	{ 0.279230f, -0.131475f, -0.760580f },
	{ 0.283489f, -0.135102f, -0.759375f },
	{ 0.288587f, -0.134959f, -0.756074f },
	{ 0.279856f, -0.128802f, -0.736394f },
	{ 0.273210f, -0.137342f, -0.743294f },
	{ 0.279560f, -0.141697f, -0.743571f },
	{ 0.274518f, -0.130392f, -0.739224f },
	{ 0.278087f, -0.125551f, -0.755191f },
	{ 0.275801f, -0.140634f, -0.744102f },
	{ 0.281763f, -0.143147f, -0.729642f },
	{ 0.277682f, -0.142204f, -0.724350f },
	{ 0.269152f, -0.143957f, -0.728707f },
	{ 0.271609f, -0.148350f, -0.728574f },
	{ 0.284033f, -0.140395f, -0.741591f },
	{ 0.272018f, -0.144771f, -0.737009f },
	{ 0.280243f, -0.146893f, -0.731984f },
	{ 0.276737f, -0.147512f, -0.735182f },
	{ 0.276318f, -0.148385f, -0.726288f },
	{ 0.274527f, -0.130304f, -0.786737f },
	{ 0.260532f, -0.145476f, -0.740598f },
	{ 0.259597f, -0.141681f, -0.739937f },
	{ 0.263900f, -0.141731f, -0.738040f },
	{ 0.277233f, -0.131367f, -0.765346f },
	{ 0.276361f, -0.125247f, -0.760840f },
	{ 0.270837f, -0.121199f, -0.762187f },
	{ 0.268072f, -0.131735f, -0.769801f },
	{ 0.272642f, -0.133849f, -0.768177f },
	{ 0.269257f, -0.131357f, -0.747071f },
	{ 0.265493f, -0.128482f, -0.749799f },
	{ 0.264994f, -0.126678f, -0.765936f },
	{ 0.262479f, -0.135710f, -0.756714f },
	{ 0.265435f, -0.123708f, -0.762808f },
	{ 0.268426f, -0.141337f, -0.740802f },
	{ 0.258972f, -0.142610f, -0.745943f },
	{ 0.265629f, -0.146284f, -0.740693f },
	{ 0.271497f, -0.138202f, -0.755654f },
	{ 0.266721f, -0.138600f, -0.757513f },
	{ 0.270295f, -0.141469f, -0.745105f },
	{ 0.262008f, -0.145146f, -0.749000f },
	{ 0.268657f, -0.144388f, -0.749096f },
	{ 0.285662f, -0.150865f, -0.712748f },
	{ 0.289021f, -0.148454f, -0.712469f },
	{ 0.305323f, -0.134508f, -0.745384f },
	{ 0.305132f, -0.128328f, -0.744213f },
	{ 0.302130f, -0.123577f, -0.746559f },
	{ 0.295781f, -0.124080f, -0.749171f },
	{ 0.294746f, -0.133986f, -0.725017f },
	{ 0.287246f, -0.143133f, -0.732889f },
	{ 0.286415f, -0.136362f, -0.730009f },
	{ 0.290195f, -0.133505f, -0.725724f },
	{ 0.298538f, -0.137280f, -0.726992f },
	{ 0.294067f, -0.132395f, -0.755545f },
	{ 0.299650f, -0.138293f, -0.750174f },
	{ 0.295215f, -0.148114f, -0.719858f },
	{ 0.291622f, -0.152606f, -0.716179f },
	{ 0.282882f, -0.147274f, -0.715366f },
	{ 0.282242f, -0.149346f, -0.720596f },
	{ 0.283601f, -0.152340f, -0.716250f },
	{ 0.288492f, -0.154177f, -0.716890f },
	{ 0.297794f, -0.143003f, -0.730033f },
	{ 0.293724f, -0.145206f, -0.732613f },
	{ 0.284325f, -0.150899f, -0.723853f },
	{ 0.292372f, -0.151804f, -0.723481f },
	{ 0.289351f, -0.151284f, -0.726068f },
	{ 0.301561f, -0.135736f, -0.764483f },
	{ 0.297881f, -0.132884f, -0.766406f },
	{ 0.306557f, -0.135497f, -0.764257f },
	{ 0.310891f, -0.125729f, -0.760023f },
	{ 0.309197f, -0.119917f, -0.761495f },
	{ 0.303388f, -0.119605f, -0.758227f },
	{ 0.297771f, -0.122791f, -0.763435f },
	{ 0.301872f, -0.150324f, -0.719526f },
	{ 0.304886f, -0.149055f, -0.715715f },
	{ 0.310177f, -0.151324f, -0.717545f },
	{ 0.320981f, -0.125950f, -0.747169f },
	{ 0.312896f, -0.125285f, -0.749712f },
	{ 0.311630f, -0.136789f, -0.753057f },
	{ 0.315797f, -0.139699f, -0.750518f },
	{ 0.306792f, -0.134399f, -0.730828f },
	{ 0.302169f, -0.146628f, -0.727564f },
	{ 0.306548f, -0.143734f, -0.735631f },
	{ 0.324263f, -0.130789f, -0.749640f },
	{ 0.314801f, -0.134661f, -0.727879f },
	{ 0.314436f, -0.146257f, -0.723598f },
	{ 0.314172f, -0.145327f, -0.733579f },
	{ 0.309268f, -0.146854f, -0.715456f },
	{ 0.302656f, -0.145457f, -0.717591f },
	{ 0.306427f, -0.152672f, -0.718346f },
	{ 0.311185f, -0.133181f, -0.728606f },
	{ 0.311368f, -0.151417f, -0.725067f },
	{ 0.306695f, -0.151294f, -0.727288f },
	{ 0.317655f, -0.110213f, -0.840515f },
	{ 0.284117f, -0.124248f, -0.817410f },
	{ 0.276016f, -0.118938f, -0.788743f },
	{ 0.317511f, -0.122314f, -0.762489f },
	{ 0.323897f, -0.121223f, -0.768970f },
	{ 0.295138f, -0.130582f, -0.767337f },
	{ 0.281613f, -0.120242f, -0.774797f },
	{ 0.275584f, -0.118100f, -0.776654f },
	{ 0.281482f, -0.132057f, -0.776983f },
	{ 0.286002f, -0.133856f, -0.772681f },
	{ 0.292341f, -0.133855f, -0.770569f },
	{ 0.282188f, -0.128096f, -0.773884f },
	{ 0.313024f, -0.126808f, -0.761925f },
	{ 0.311650f, -0.131773f, -0.762828f },
	{ 0.296088f, -0.126205f, -0.765752f },
	{ 0.283354f, -0.120229f, -0.770142f },
	{ 0.289779f, -0.118327f, -0.765198f },
	{ 0.296540f, -0.120036f, -0.767366f },
	{ 0.290932f, -0.112848f, -0.777311f },
	{ 0.308220f, -0.114391f, -0.770962f },
	{ 0.300586f, -0.114261f, -0.776708f },
	{ 0.315448f, -0.119806f, -0.766643f },
	{ 0.325436f, -0.135164f, -0.764846f },
	{ 0.320857f, -0.138082f, -0.747450f },
	{ 0.319454f, -0.138714f, -0.764630f },
	{ 0.314591f, -0.137228f, -0.764503f },
	{ 0.318313f, -0.141537f, -0.782445f },
	{ 0.310196f, -0.132480f, -0.762938f },
	{ 0.310519f, -0.138883f, -0.771873f },
	{ 0.297287f, -0.135201f, -0.772882f },
	{ 0.292768f, -0.137480f, -0.788081f },
	{ 0.275523f, -0.132945f, -0.779982f },
	{ 0.341219f, -0.174504f, -0.766647f },
	{ 0.340911f, -0.170944f, -0.761943f },
	{ 0.342052f, -0.158917f, -0.771247f },
	{ 0.336621f, -0.165442f, -0.762127f },
	{ 0.340570f, -0.167189f, -0.761991f },
	{ 0.340471f, -0.143013f, -0.787925f },
	{ 0.336949f, -0.152807f, -0.777187f },
	{ 0.295940f, -0.141341f, -0.813753f },
	{ 0.283199f, -0.114634f, -0.788244f },
	{ 0.311013f, -0.112424f, -0.790214f },
	{ 0.324188f, -0.141577f, -0.781236f },
	{ 0.296050f, -0.117660f, -0.833302f },
	{ 0.330732f, -0.129624f, -0.777527f },
	{ 0.283993f, -0.115295f, -0.780373f },
	{ 0.331519f, -0.138266f, -0.784804f },
	{ 0.347032f, -0.159241f, -0.778042f },
	{ 0.346054f, -0.163326f, -0.782423f },
	{ 0.333676f, -0.144418f, -0.786856f },
	{ 0.346850f, -0.148004f, -0.799415f },
	{ 0.344898f, -0.142384f, -0.793508f },
	{ 0.334453f, -0.123765f, -0.797935f },
	{ 0.312441f, -0.144748f, -0.842135f },
	{ 0.306556f, -0.141607f, -0.832244f },
	{ 0.295095f, -0.140700f, -0.823479f },
	{ 0.328910f, -0.142835f, -0.785300f },
	{ 0.326414f, -0.117669f, -0.793353f },
	{ 0.308728f, -0.143767f, -0.819358f },
	{ 0.330460f, -0.116460f, -0.824422f },
	{ 0.330611f, -0.113746f, -0.836773f },
	{ 0.307403f, -0.112231f, -0.843671f },
	{ 0.300671f, -0.116030f, -0.845687f },
	{ 0.309722f, -0.139336f, -0.789561f },
	{ 0.307674f, -0.142863f, -0.805465f },
	{ 0.318604f, -0.148450f, -0.791782f },
	{ 0.317794f, -0.146030f, -0.829084f },
	{ 0.315277f, -0.149765f, -0.802877f },
	{ 0.337222f, -0.133050f, -0.792636f },
	{ 0.336345f, -0.137354f, -0.788851f },
	{ 0.322673f, -0.151738f, -0.807884f },
	{ 0.329450f, -0.149854f, -0.790201f },
	{ 0.328749f, -0.153341f, -0.795063f },
	{ 0.341829f, -0.153867f, -0.803177f },
	{ 0.332657f, -0.151763f, -0.809027f },
	{ 0.335876f, -0.142545f, -0.826931f },
	{ 0.340831f, -0.137746f, -0.833763f },
	{ 0.328782f, -0.146256f, -0.825238f },
	{ 0.331084f, -0.146653f, -0.836672f },
	{ 0.336938f, -0.146789f, -0.813953f },
	{ 0.338895f, -0.139028f, -0.824404f },
	{ 0.340519f, -0.141010f, -0.813976f },
	{ 0.336546f, -0.122780f, -0.823222f },
	{ 0.342079f, -0.135986f, -0.802350f },
	{ 0.339948f, -0.130262f, -0.822731f },
	{ 0.341321f, -0.125538f, -0.833659f },
	{ 0.298730f, -0.134609f, -0.846304f },
	{ 0.297214f, -0.124857f, -0.846757f }
};

GLuint indices_zhongzhiUp[][3] = {
	{ 71, 70, 77 },
	{ 75, 63, 76 },
	{ 80, 76, 62 },
	{ 80, 62, 79 },
	{ 75, 81, 72 },
	{ 85, 82, 84 },
	{ 79, 77, 78 },
	{ 78, 77, 70 },
	{ 63, 72, 68 },
	{ 83, 69, 85 },
	{ 83, 85, 80 },
	{ 69, 83, 78 },
	{ 62, 63, 77 },
	{ 62, 76, 63 },
	{ 85, 69, 82 },
	{ 79, 62, 77 },
	{ 75, 84, 81 },
	{ 82, 81, 84 },
	{ 78, 70, 69 },
	{ 63, 75, 72 },
	{ 75, 76, 84 },
	{ 68, 71, 63 },
	{ 63, 71, 77 },
	{ 80, 85, 84 },
	{ 79, 83, 80 },
	{ 78, 83, 79 },
	{ 80, 84, 76 }
};

GLfloat vertices_zhongzhiMiddle[][3] = {
	{ 0.331095f, -0.164886f, -0.767095f },
	{ 0.333909f, -0.162131f, -0.765916f },
	{ 0.333419f, -0.152578f, -0.781370f },
	{ 0.331594f, -0.155330f, -0.786040f },
	{ 0.333363f, -0.162820f, -0.784735f },
	{ 0.333860f, -0.170519f, -0.763611f },
	{ 0.332261f, -0.169355f, -0.777165f },
	{ 0.288834f, -0.135694f, -0.822982f },
	{ 0.284613f, -0.129600f, -0.820453f },
	{ 0.336222f, -0.173942f, -0.773186f },
	{ 0.329950f, -0.168284f, -0.771319f },
	{ 0.336012f, -0.174246f, -0.765480f },
	{ 0.332429f, -0.156824f, -0.796480f },
	{ 0.340746f, -0.165930f, -0.785301f },
	{ 0.298418f, -0.135220f, -0.837379f },
	{ 0.293536f, -0.124100f, -0.836561f },
	{ 0.270343f, -0.142329f, -0.725608f },
	{ 0.272458f, -0.143735f, -0.723160f },
	{ 0.277564f, -0.145941f, -0.724083f },
	{ 0.284822f, -0.134667f, -0.735861f },
	{ 0.283746f, -0.120927f, -0.754985f },
	{ 0.290300f, -0.124436f, -0.753791f },
	{ 0.279230f, -0.131475f, -0.760580f },
	{ 0.283489f, -0.135102f, -0.759375f },
	{ 0.288587f, -0.134959f, -0.756074f },
	{ 0.279856f, -0.128802f, -0.736394f },
	{ 0.273210f, -0.137342f, -0.743294f },
	{ 0.279560f, -0.141697f, -0.743571f },
	{ 0.274518f, -0.130392f, -0.739224f },
	{ 0.278087f, -0.125551f, -0.755191f },
	{ 0.275801f, -0.140634f, -0.744102f },
	{ 0.281763f, -0.143147f, -0.729642f },
	{ 0.277682f, -0.142204f, -0.724350f },
	{ 0.269152f, -0.143957f, -0.728707f },
	{ 0.271609f, -0.148350f, -0.728574f },
	{ 0.284033f, -0.140395f, -0.741591f },
	{ 0.272018f, -0.144771f, -0.737009f },
	{ 0.280243f, -0.146893f, -0.731984f },
	{ 0.276737f, -0.147512f, -0.735182f },
	{ 0.276318f, -0.148385f, -0.726288f },
	{ 0.274527f, -0.130304f, -0.786737f },
	{ 0.260532f, -0.145476f, -0.740598f },
	{ 0.259597f, -0.141681f, -0.739937f },
	{ 0.263900f, -0.141731f, -0.738040f },
	{ 0.277233f, -0.131367f, -0.765346f },
	{ 0.276361f, -0.125247f, -0.760840f },
	{ 0.270837f, -0.121199f, -0.762187f },
	{ 0.268072f, -0.131735f, -0.769801f },
	{ 0.272642f, -0.133849f, -0.768177f },
	{ 0.269257f, -0.131357f, -0.747071f },
	{ 0.265493f, -0.128482f, -0.749799f },
	{ 0.264994f, -0.126678f, -0.765936f },
	{ 0.262479f, -0.135710f, -0.756714f },
	{ 0.265435f, -0.123708f, -0.762808f },
	{ 0.268426f, -0.141337f, -0.740802f },
	{ 0.258972f, -0.142610f, -0.745943f },
	{ 0.265629f, -0.146284f, -0.740693f },
	{ 0.271497f, -0.138202f, -0.755654f },
	{ 0.266721f, -0.138600f, -0.757513f },
	{ 0.270295f, -0.141469f, -0.745105f },
	{ 0.262008f, -0.145146f, -0.749000f },
	{ 0.268657f, -0.144388f, -0.749096f },
	{ 0.285662f, -0.150865f, -0.712748f },
	{ 0.289021f, -0.148454f, -0.712469f },
	{ 0.305323f, -0.134508f, -0.745384f },
	{ 0.305132f, -0.128328f, -0.744213f },
	{ 0.302130f, -0.123577f, -0.746559f },
	{ 0.295781f, -0.124080f, -0.749171f },
	{ 0.294746f, -0.133986f, -0.725017f },
	{ 0.287246f, -0.143133f, -0.732889f },
	{ 0.286415f, -0.136362f, -0.730009f },
	{ 0.290195f, -0.133505f, -0.725724f },
	{ 0.298538f, -0.137280f, -0.726992f },
	{ 0.294067f, -0.132395f, -0.755545f },
	{ 0.299650f, -0.138293f, -0.750174f },
	{ 0.295215f, -0.148114f, -0.719858f },
	{ 0.291622f, -0.152606f, -0.716179f },
	{ 0.282882f, -0.147274f, -0.715366f },
	{ 0.282242f, -0.149346f, -0.720596f },
	{ 0.283601f, -0.152340f, -0.716250f },
	{ 0.288492f, -0.154177f, -0.716890f },
	{ 0.297794f, -0.143003f, -0.730033f },
	{ 0.293724f, -0.145206f, -0.732613f },
	{ 0.284325f, -0.150899f, -0.723853f },
	{ 0.292372f, -0.151804f, -0.723481f },
	{ 0.289351f, -0.151284f, -0.726068f },
	{ 0.301561f, -0.135736f, -0.764483f },
	{ 0.297881f, -0.132884f, -0.766406f },
	{ 0.306557f, -0.135497f, -0.764257f },
	{ 0.310891f, -0.125729f, -0.760023f },
	{ 0.309197f, -0.119917f, -0.761495f },
	{ 0.303388f, -0.119605f, -0.758227f },
	{ 0.297771f, -0.122791f, -0.763435f },
	{ 0.301872f, -0.150324f, -0.719526f },
	{ 0.304886f, -0.149055f, -0.715715f },
	{ 0.310177f, -0.151324f, -0.717545f },
	{ 0.320981f, -0.125950f, -0.747169f },
	{ 0.312896f, -0.125285f, -0.749712f },
	{ 0.311630f, -0.136789f, -0.753057f },
	{ 0.315797f, -0.139699f, -0.750518f },
	{ 0.306792f, -0.134399f, -0.730828f },
	{ 0.302169f, -0.146628f, -0.727564f },
	{ 0.306548f, -0.143734f, -0.735631f },
	{ 0.324263f, -0.130789f, -0.749640f },
	{ 0.314801f, -0.134661f, -0.727879f },
	{ 0.314436f, -0.146257f, -0.723598f },
	{ 0.314172f, -0.145327f, -0.733579f },
	{ 0.309268f, -0.146854f, -0.715456f },
	{ 0.302656f, -0.145457f, -0.717591f },
	{ 0.306427f, -0.152672f, -0.718346f },
	{ 0.311185f, -0.133181f, -0.728606f },
	{ 0.311368f, -0.151417f, -0.725067f },
	{ 0.306695f, -0.151294f, -0.727288f },
	{ 0.317655f, -0.110213f, -0.840515f },
	{ 0.284117f, -0.124248f, -0.817410f },
	{ 0.276016f, -0.118938f, -0.788743f },
	{ 0.317511f, -0.122314f, -0.762489f },
	{ 0.323897f, -0.121223f, -0.768970f },
	{ 0.295138f, -0.130582f, -0.767337f },
	{ 0.281613f, -0.120242f, -0.774797f },
	{ 0.275584f, -0.118100f, -0.776654f },
	{ 0.281482f, -0.132057f, -0.776983f },
	{ 0.286002f, -0.133856f, -0.772681f },
	{ 0.292341f, -0.133855f, -0.770569f },
	{ 0.282188f, -0.128096f, -0.773884f },
	{ 0.313024f, -0.126808f, -0.761925f },
	{ 0.311650f, -0.131773f, -0.762828f },
	{ 0.296088f, -0.126205f, -0.765752f },
	{ 0.283354f, -0.120229f, -0.770142f },
	{ 0.289779f, -0.118327f, -0.765198f },
	{ 0.296540f, -0.120036f, -0.767366f },
	{ 0.290932f, -0.112848f, -0.777311f },
	{ 0.308220f, -0.114391f, -0.770962f },
	{ 0.300586f, -0.114261f, -0.776708f },
	{ 0.315448f, -0.119806f, -0.766643f },
	{ 0.325436f, -0.135164f, -0.764846f },
	{ 0.320857f, -0.138082f, -0.747450f },
	{ 0.319454f, -0.138714f, -0.764630f },
	{ 0.314591f, -0.137228f, -0.764503f },
	{ 0.318313f, -0.141537f, -0.782445f },
	{ 0.310196f, -0.132480f, -0.762938f },
	{ 0.310519f, -0.138883f, -0.771873f },
	{ 0.297287f, -0.135201f, -0.772882f },
	{ 0.292768f, -0.137480f, -0.788081f },
	{ 0.275523f, -0.132945f, -0.779982f },
	{ 0.341219f, -0.174504f, -0.766647f },
	{ 0.340911f, -0.170944f, -0.761943f },
	{ 0.342052f, -0.158917f, -0.771247f },
	{ 0.336621f, -0.165442f, -0.762127f },
	{ 0.340570f, -0.167189f, -0.761991f },
	{ 0.340471f, -0.143013f, -0.787925f },
	{ 0.336949f, -0.152807f, -0.777187f },
	{ 0.295940f, -0.141341f, -0.813753f },
	{ 0.283199f, -0.114634f, -0.788244f },
	{ 0.311013f, -0.112424f, -0.790214f },
	{ 0.324188f, -0.141577f, -0.781236f },
	{ 0.296050f, -0.117660f, -0.833302f },
	{ 0.330732f, -0.129624f, -0.777527f },
	{ 0.283993f, -0.115295f, -0.780373f },
	{ 0.331519f, -0.138266f, -0.784804f },
	{ 0.347032f, -0.159241f, -0.778042f },
	{ 0.346054f, -0.163326f, -0.782423f },
	{ 0.333676f, -0.144418f, -0.786856f },
	{ 0.346850f, -0.148004f, -0.799415f },
	{ 0.344898f, -0.142384f, -0.793508f },
	{ 0.334453f, -0.123765f, -0.797935f },
	{ 0.312441f, -0.144748f, -0.842135f },
	{ 0.306556f, -0.141607f, -0.832244f },
	{ 0.295095f, -0.140700f, -0.823479f },
	{ 0.328910f, -0.142835f, -0.785300f },
	{ 0.326414f, -0.117669f, -0.793353f },
	{ 0.308728f, -0.143767f, -0.819358f },
	{ 0.330460f, -0.116460f, -0.824422f },
	{ 0.330611f, -0.113746f, -0.836773f },
	{ 0.307403f, -0.112231f, -0.843671f },
	{ 0.300671f, -0.116030f, -0.845687f },
	{ 0.309722f, -0.139336f, -0.789561f },
	{ 0.307674f, -0.142863f, -0.805465f },
	{ 0.318604f, -0.148450f, -0.791782f },
	{ 0.317794f, -0.146030f, -0.829084f },
	{ 0.315277f, -0.149765f, -0.802877f },
	{ 0.337222f, -0.133050f, -0.792636f },
	{ 0.336345f, -0.137354f, -0.788851f },
	{ 0.322673f, -0.151738f, -0.807884f },
	{ 0.329450f, -0.149854f, -0.790201f },
	{ 0.328749f, -0.153341f, -0.795063f },
	{ 0.341829f, -0.153867f, -0.803177f },
	{ 0.332657f, -0.151763f, -0.809027f },
	{ 0.335876f, -0.142545f, -0.826931f },
	{ 0.340831f, -0.137746f, -0.833763f },
	{ 0.328782f, -0.146256f, -0.825238f },
	{ 0.331084f, -0.146653f, -0.836672f },
	{ 0.336938f, -0.146789f, -0.813953f },
	{ 0.338895f, -0.139028f, -0.824404f },
	{ 0.340519f, -0.141010f, -0.813976f },
	{ 0.336546f, -0.122780f, -0.823222f },
	{ 0.342079f, -0.135986f, -0.802350f },
	{ 0.339948f, -0.130262f, -0.822731f },
	{ 0.341321f, -0.125538f, -0.833659f },
	{ 0.298730f, -0.134609f, -0.846304f },
	{ 0.297214f, -0.124857f, -0.846757f }
};

GLuint indices_zhongzhiMiddle[][3] = {
	{ 67, 71, 66 },
	{ 68, 66, 71 },
	{ 72, 65, 68 },
	{ 69, 70, 73 },
	{ 68, 65, 66 },
	{ 74, 81, 82 },
	{ 74, 69, 73 },
	{ 69, 74, 82 },
	{ 85, 69, 82 },
	{ 67, 70, 71 },
	{ 64, 65, 72 },
	{ 72, 81, 64 },
	{ 64, 81, 74 }
};

GLfloat vertices_zhongzhiDown[][3] = {
	{ 0.331095f, -0.164886f, -0.767095f },
	{ 0.333909f, -0.162131f, -0.765916f },
	{ 0.333419f, -0.152578f, -0.781370f },
	{ 0.331594f, -0.155330f, -0.786040f },
	{ 0.333363f, -0.162820f, -0.784735f },
	{ 0.333860f, -0.170519f, -0.763611f },
	{ 0.332261f, -0.169355f, -0.777165f },
	{ 0.288834f, -0.135694f, -0.822982f },
	{ 0.284613f, -0.129600f, -0.820453f },
	{ 0.336222f, -0.173942f, -0.773186f },
	{ 0.329950f, -0.168284f, -0.771319f },
	{ 0.336012f, -0.174246f, -0.765480f },
	{ 0.332429f, -0.156824f, -0.796480f },
	{ 0.340746f, -0.165930f, -0.785301f },
	{ 0.298418f, -0.135220f, -0.837379f },
	{ 0.293536f, -0.124100f, -0.836561f },
	{ 0.270343f, -0.142329f, -0.725608f },
	{ 0.272458f, -0.143735f, -0.723160f },
	{ 0.277564f, -0.145941f, -0.724083f },
	{ 0.284822f, -0.134667f, -0.735861f },
	{ 0.283746f, -0.120927f, -0.754985f },
	{ 0.290300f, -0.124436f, -0.753791f },
	{ 0.279230f, -0.131475f, -0.760580f },
	{ 0.283489f, -0.135102f, -0.759375f },
	{ 0.288587f, -0.134959f, -0.756074f },
	{ 0.279856f, -0.128802f, -0.736394f },
	{ 0.273210f, -0.137342f, -0.743294f },
	{ 0.279560f, -0.141697f, -0.743571f },
	{ 0.274518f, -0.130392f, -0.739224f },
	{ 0.278087f, -0.125551f, -0.755191f },
	{ 0.275801f, -0.140634f, -0.744102f },
	{ 0.281763f, -0.143147f, -0.729642f },
	{ 0.277682f, -0.142204f, -0.724350f },
	{ 0.269152f, -0.143957f, -0.728707f },
	{ 0.271609f, -0.148350f, -0.728574f },
	{ 0.284033f, -0.140395f, -0.741591f },
	{ 0.272018f, -0.144771f, -0.737009f },
	{ 0.280243f, -0.146893f, -0.731984f },
	{ 0.276737f, -0.147512f, -0.735182f },
	{ 0.276318f, -0.148385f, -0.726288f },
	{ 0.274527f, -0.130304f, -0.786737f },
	{ 0.260532f, -0.145476f, -0.740598f },
	{ 0.259597f, -0.141681f, -0.739937f },
	{ 0.263900f, -0.141731f, -0.738040f },
	{ 0.277233f, -0.131367f, -0.765346f },
	{ 0.276361f, -0.125247f, -0.760840f },
	{ 0.270837f, -0.121199f, -0.762187f },
	{ 0.268072f, -0.131735f, -0.769801f },
	{ 0.272642f, -0.133849f, -0.768177f },
	{ 0.269257f, -0.131357f, -0.747071f },
	{ 0.265493f, -0.128482f, -0.749799f },
	{ 0.264994f, -0.126678f, -0.765936f },
	{ 0.262479f, -0.135710f, -0.756714f },
	{ 0.265435f, -0.123708f, -0.762808f },
	{ 0.268426f, -0.141337f, -0.740802f },
	{ 0.258972f, -0.142610f, -0.745943f },
	{ 0.265629f, -0.146284f, -0.740693f },
	{ 0.271497f, -0.138202f, -0.755654f },
	{ 0.266721f, -0.138600f, -0.757513f },
	{ 0.270295f, -0.141469f, -0.745105f },
	{ 0.262008f, -0.145146f, -0.749000f },
	{ 0.268657f, -0.144388f, -0.749096f },
	{ 0.285662f, -0.150865f, -0.712748f },
	{ 0.289021f, -0.148454f, -0.712469f },
	{ 0.305323f, -0.134508f, -0.745384f },
	{ 0.305132f, -0.128328f, -0.744213f },
	{ 0.302130f, -0.123577f, -0.746559f },
	{ 0.295781f, -0.124080f, -0.749171f },
	{ 0.294746f, -0.133986f, -0.725017f },
	{ 0.287246f, -0.143133f, -0.732889f },
	{ 0.286415f, -0.136362f, -0.730009f },
	{ 0.290195f, -0.133505f, -0.725724f },
	{ 0.298538f, -0.137280f, -0.726992f },
	{ 0.294067f, -0.132395f, -0.755545f },
	{ 0.299650f, -0.138293f, -0.750174f },
	{ 0.295215f, -0.148114f, -0.719858f },
	{ 0.291622f, -0.152606f, -0.716179f },
	{ 0.282882f, -0.147274f, -0.715366f },
	{ 0.282242f, -0.149346f, -0.720596f },
	{ 0.283601f, -0.152340f, -0.716250f },
	{ 0.288492f, -0.154177f, -0.716890f },
	{ 0.297794f, -0.143003f, -0.730033f },
	{ 0.293724f, -0.145206f, -0.732613f },
	{ 0.284325f, -0.150899f, -0.723853f },
	{ 0.292372f, -0.151804f, -0.723481f },
	{ 0.289351f, -0.151284f, -0.726068f },
	{ 0.301561f, -0.135736f, -0.764483f },
	{ 0.297881f, -0.132884f, -0.766406f },
	{ 0.306557f, -0.135497f, -0.764257f },
	{ 0.310891f, -0.125729f, -0.760023f },
	{ 0.309197f, -0.119917f, -0.761495f },
	{ 0.303388f, -0.119605f, -0.758227f },
	{ 0.297771f, -0.122791f, -0.763435f },
	{ 0.301872f, -0.150324f, -0.719526f },
	{ 0.304886f, -0.149055f, -0.715715f },
	{ 0.310177f, -0.151324f, -0.717545f },
	{ 0.320981f, -0.125950f, -0.747169f },
	{ 0.312896f, -0.125285f, -0.749712f },
	{ 0.311630f, -0.136789f, -0.753057f },
	{ 0.315797f, -0.139699f, -0.750518f },
	{ 0.306792f, -0.134399f, -0.730828f },
	{ 0.302169f, -0.146628f, -0.727564f },
	{ 0.306548f, -0.143734f, -0.735631f },
	{ 0.324263f, -0.130789f, -0.749640f },
	{ 0.314801f, -0.134661f, -0.727879f },
	{ 0.314436f, -0.146257f, -0.723598f },
	{ 0.314172f, -0.145327f, -0.733579f },
	{ 0.309268f, -0.146854f, -0.715456f },
	{ 0.302656f, -0.145457f, -0.717591f },
	{ 0.306427f, -0.152672f, -0.718346f },
	{ 0.311185f, -0.133181f, -0.728606f },
	{ 0.311368f, -0.151417f, -0.725067f },
	{ 0.306695f, -0.151294f, -0.727288f },
	{ 0.317655f, -0.110213f, -0.840515f },
	{ 0.284117f, -0.124248f, -0.817410f },
	{ 0.276016f, -0.118938f, -0.788743f },
	{ 0.317511f, -0.122314f, -0.762489f },
	{ 0.323897f, -0.121223f, -0.768970f },
	{ 0.295138f, -0.130582f, -0.767337f },
	{ 0.281613f, -0.120242f, -0.774797f },
	{ 0.275584f, -0.118100f, -0.776654f },
	{ 0.281482f, -0.132057f, -0.776983f },
	{ 0.286002f, -0.133856f, -0.772681f },
	{ 0.292341f, -0.133855f, -0.770569f },
	{ 0.282188f, -0.128096f, -0.773884f },
	{ 0.313024f, -0.126808f, -0.761925f },
	{ 0.311650f, -0.131773f, -0.762828f },
	{ 0.296088f, -0.126205f, -0.765752f },
	{ 0.283354f, -0.120229f, -0.770142f },
	{ 0.289779f, -0.118327f, -0.765198f },
	{ 0.296540f, -0.120036f, -0.767366f },
	{ 0.290932f, -0.112848f, -0.777311f },
	{ 0.308220f, -0.114391f, -0.770962f },
	{ 0.300586f, -0.114261f, -0.776708f },
	{ 0.315448f, -0.119806f, -0.766643f },
	{ 0.325436f, -0.135164f, -0.764846f },
	{ 0.320857f, -0.138082f, -0.747450f },
	{ 0.319454f, -0.138714f, -0.764630f },
	{ 0.314591f, -0.137228f, -0.764503f },
	{ 0.318313f, -0.141537f, -0.782445f },
	{ 0.310196f, -0.132480f, -0.762938f },
	{ 0.310519f, -0.138883f, -0.771873f },
	{ 0.297287f, -0.135201f, -0.772882f },
	{ 0.292768f, -0.137480f, -0.788081f },
	{ 0.275523f, -0.132945f, -0.779982f },
	{ 0.341219f, -0.174504f, -0.766647f },
	{ 0.340911f, -0.170944f, -0.761943f },
	{ 0.342052f, -0.158917f, -0.771247f },
	{ 0.336621f, -0.165442f, -0.762127f },
	{ 0.340570f, -0.167189f, -0.761991f },
	{ 0.340471f, -0.143013f, -0.787925f },
	{ 0.336949f, -0.152807f, -0.777187f },
	{ 0.295940f, -0.141341f, -0.813753f },
	{ 0.283199f, -0.114634f, -0.788244f },
	{ 0.311013f, -0.112424f, -0.790214f },
	{ 0.324188f, -0.141577f, -0.781236f },
	{ 0.296050f, -0.117660f, -0.833302f },
	{ 0.330732f, -0.129624f, -0.777527f },
	{ 0.283993f, -0.115295f, -0.780373f },
	{ 0.331519f, -0.138266f, -0.784804f },
	{ 0.347032f, -0.159241f, -0.778042f },
	{ 0.346054f, -0.163326f, -0.782423f },
	{ 0.333676f, -0.144418f, -0.786856f },
	{ 0.346850f, -0.148004f, -0.799415f },
	{ 0.344898f, -0.142384f, -0.793508f },
	{ 0.334453f, -0.123765f, -0.797935f },
	{ 0.312441f, -0.144748f, -0.842135f },
	{ 0.306556f, -0.141607f, -0.832244f },
	{ 0.295095f, -0.140700f, -0.823479f },
	{ 0.328910f, -0.142835f, -0.785300f },
	{ 0.326414f, -0.117669f, -0.793353f },
	{ 0.308728f, -0.143767f, -0.819358f },
	{ 0.330460f, -0.116460f, -0.824422f },
	{ 0.330611f, -0.113746f, -0.836773f },
	{ 0.307403f, -0.112231f, -0.843671f },
	{ 0.300671f, -0.116030f, -0.845687f },
	{ 0.309722f, -0.139336f, -0.789561f },
	{ 0.307674f, -0.142863f, -0.805465f },
	{ 0.318604f, -0.148450f, -0.791782f },
	{ 0.317794f, -0.146030f, -0.829084f },
	{ 0.315277f, -0.149765f, -0.802877f },
	{ 0.337222f, -0.133050f, -0.792636f },
	{ 0.336345f, -0.137354f, -0.788851f },
	{ 0.322673f, -0.151738f, -0.807884f },
	{ 0.329450f, -0.149854f, -0.790201f },
	{ 0.328749f, -0.153341f, -0.795063f },
	{ 0.341829f, -0.153867f, -0.803177f },
	{ 0.332657f, -0.151763f, -0.809027f },
	{ 0.335876f, -0.142545f, -0.826931f },
	{ 0.340831f, -0.137746f, -0.833763f },
	{ 0.328782f, -0.146256f, -0.825238f },
	{ 0.331084f, -0.146653f, -0.836672f },
	{ 0.336938f, -0.146789f, -0.813953f },
	{ 0.338895f, -0.139028f, -0.824404f },
	{ 0.340519f, -0.141010f, -0.813976f },
	{ 0.336546f, -0.122780f, -0.823222f },
	{ 0.342079f, -0.135986f, -0.802350f },
	{ 0.339948f, -0.130262f, -0.822731f },
	{ 0.341321f, -0.125538f, -0.833659f },
	{ 0.298730f, -0.134609f, -0.846304f },
	{ 0.297214f, -0.124857f, -0.846757f }
};

GLuint indices_zhongzhiDown[][3] = {
	{ 88, 64, 74 },
	{ 92, 70, 67 },
	{ 86, 74, 73 },
	{ 73, 87, 86 },
	{ 86, 88, 74 },
	{ 65, 89, 90 },
	{ 65, 64, 89 },
	{ 140, 89, 64 },
	{ 66, 90, 91 },
	{ 92, 91, 130 },
	{ 67, 70, 71 },
	{ 64, 65, 72 },
	{ 72, 81, 64 },
	{ 88, 140, 64 },
	{ 66, 65, 90 },
	{ 67, 91, 92 },
	{ 67, 66, 91 },
	{ 64, 81, 74 },
	{ 70, 92, 73 },
	{ 92, 127, 73 },
	{ 90, 89, 125 },
	{ 127, 118, 87 },
	{ 126, 125, 89 },
	{ 130, 127, 92 },
	{ 87, 73, 127 },
	{ 89, 140, 126 }
};

void computeMeshNormals(GLfloat(*vertices)[3], int vertexCount, GLuint(*indices)[3], int faceCount, GLfloat(*normals)[3]) {
	// Reset all normals
	for (int i = 0; i < vertexCount; i++) {
		normals[i][0] = normals[i][1] = normals[i][2] = 0.0f;
	}

	// Accumulate face normals
	for (int i = 0; i < faceCount; i++) {
		GLuint i0 = indices[i][0], i1 = indices[i][1], i2 = indices[i][2];
		GLfloat* v0 = vertices[i0], * v1 = vertices[i1], * v2 = vertices[i2];

		GLfloat e1[3] = { v1[0] - v0[0], v1[1] - v0[1], v1[2] - v0[2] };
		GLfloat e2[3] = { v2[0] - v0[0], v2[1] - v0[1], v2[2] - v0[2] };

		GLfloat n[3] = {
			e1[1] * e2[2] - e1[2] * e2[1],
			e1[2] * e2[0] - e1[0] * e2[2],
			e1[0] * e2[1] - e1[1] * e2[0]
		};

		GLfloat len = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
		if (len > 1e-6f) { n[0] /= len; n[1] /= len; n[2] /= len; }

		normals[i0][0] += n[0]; normals[i0][1] += n[1]; normals[i0][2] += n[2];
		normals[i1][0] += n[0]; normals[i1][1] += n[1]; normals[i1][2] += n[2];
		normals[i2][0] += n[0]; normals[i2][1] += n[1]; normals[i2][2] += n[2];
	}

	// Normalize per vertex
	for (int i = 0; i < vertexCount; i++) {
		GLfloat* n = normals[i];
		GLfloat len = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
		if (len > 1e-6f) { n[0] /= len; n[1] /= len; n[2] /= len; }
	}
}

// Thumb
GLfloat normals_thumbUp[sizeof(vertices_thumbUp) / sizeof(vertices_thumbUp[0])][3];
GLfloat normals_thumbDown[sizeof(vertices_thumbDown) / sizeof(vertices_thumbDown[0])][3];

// ShiZhi (Index finger)
GLfloat normals_shizhiUp[sizeof(vertices_shizhiUp) / sizeof(vertices_shizhiUp[0])][3];
GLfloat normals_shizhiMiddle[sizeof(vertices_shizhiMiddle) / sizeof(vertices_shizhiMiddle[0])][3];
GLfloat normals_shizhiDown[sizeof(vertices_shizhiDown) / sizeof(vertices_shizhiDown[0])][3];

// ZhongZhi (Middle finger)
GLfloat normals_zhongzhiUp[sizeof(vertices_zhongzhiUp) / sizeof(vertices_zhongzhiUp[0])][3];
GLfloat normals_zhongzhiMiddle[sizeof(vertices_zhongzhiMiddle) / sizeof(vertices_zhongzhiMiddle[0])][3];
GLfloat normals_zhongzhiDown[sizeof(vertices_zhongzhiDown) / sizeof(vertices_zhongzhiDown[0])][3];

// WuMingZhi (Ring finger)
GLfloat normals_wumingzhiUp[sizeof(vertices_wumingzhiUp) / sizeof(vertices_wumingzhiUp[0])][3];
GLfloat normals_wumingzhiDown[sizeof(vertices_wumingzhiDown) / sizeof(vertices_wumingzhiDown[0])][3];

// XiaoZhi (Little finger)
GLfloat normals_xiaozhiUp[sizeof(vertices_xiaozhiUp) / sizeof(vertices_xiaozhiUp[0])][3];
GLfloat normals_xiaozhiDown[sizeof(vertices_xiaozhiDown) / sizeof(vertices_xiaozhiDown[0])][3];
GLfloat normals_palm[sizeof(vertices) / sizeof(vertices[0])][3];

void setupAllNormals() {
	// Thumb
	computeMeshNormals(vertices_thumbUp, sizeof(vertices_thumbUp) / sizeof(vertices_thumbUp[0]),
		indices_thumbUp, sizeof(indices_thumbUp) / sizeof(indices_thumbUp[0]),
		normals_thumbUp);
	computeMeshNormals(vertices_thumbDown, sizeof(vertices_thumbDown) / sizeof(vertices_thumbDown[0]),
		indices_thumbDown, sizeof(indices_thumbDown) / sizeof(indices_thumbDown[0]),
		normals_thumbDown);

	// ShiZhi
	computeMeshNormals(vertices_shizhiUp, sizeof(vertices_shizhiUp) / sizeof(vertices_shizhiUp[0]),
		indices_shizhiUp, sizeof(indices_shizhiUp) / sizeof(indices_shizhiUp[0]),
		normals_shizhiUp);
	computeMeshNormals(vertices_shizhiMiddle, sizeof(vertices_shizhiMiddle) / sizeof(vertices_shizhiMiddle[0]),
		indices_shizhiMiddle, sizeof(indices_shizhiMiddle) / sizeof(indices_shizhiMiddle[0]),
		normals_shizhiMiddle);
	computeMeshNormals(vertices_shizhiDown, sizeof(vertices_shizhiDown) / sizeof(vertices_shizhiDown[0]),
		indices_shizhiDown, sizeof(indices_shizhiDown) / sizeof(indices_shizhiDown[0]),
		normals_shizhiDown);

	// ZhongZhi
	computeMeshNormals(vertices_zhongzhiUp, sizeof(vertices_zhongzhiUp) / sizeof(vertices_zhongzhiUp[0]),
		indices_zhongzhiUp, sizeof(indices_zhongzhiUp) / sizeof(indices_zhongzhiUp[0]),
		normals_zhongzhiUp);
	computeMeshNormals(vertices_zhongzhiMiddle, sizeof(vertices_zhongzhiMiddle) / sizeof(vertices_zhongzhiMiddle[0]),
		indices_zhongzhiMiddle, sizeof(indices_zhongzhiMiddle) / sizeof(indices_zhongzhiMiddle[0]),
		normals_zhongzhiMiddle);
	computeMeshNormals(vertices_zhongzhiDown, sizeof(vertices_zhongzhiDown) / sizeof(vertices_zhongzhiDown[0]),
		indices_zhongzhiDown, sizeof(indices_zhongzhiDown) / sizeof(indices_zhongzhiDown[0]),
		normals_zhongzhiDown);

	// WuMingZhi
	computeMeshNormals(vertices_wumingzhiUp, sizeof(vertices_wumingzhiUp) / sizeof(vertices_wumingzhiUp[0]),
		indices_wumingzhiUp, sizeof(indices_wumingzhiUp) / sizeof(indices_wumingzhiUp[0]),
		normals_wumingzhiUp);
	computeMeshNormals(vertices_wumingzhiDown, sizeof(vertices_wumingzhiDown) / sizeof(vertices_wumingzhiDown[0]),
		indices_wumingzhiDown, sizeof(indices_wumingzhiDown) / sizeof(indices_wumingzhiDown[0]),
		normals_wumingzhiDown);

	// XiaoZhi
	computeMeshNormals(vertices_xiaozhiUp, sizeof(vertices_xiaozhiUp) / sizeof(vertices_xiaozhiUp[0]),
		indices_xiaozhiUp, sizeof(indices_xiaozhiUp) / sizeof(indices_xiaozhiUp[0]),
		normals_xiaozhiUp);
	computeMeshNormals(vertices_xiaozhiDown, sizeof(vertices_xiaozhiDown) / sizeof(vertices_xiaozhiDown[0]),
		indices_xiaozhiDown, sizeof(indices_xiaozhiDown) / sizeof(indices_xiaozhiDown[0]),
		normals_xiaozhiDown);

	// Palm
	computeMeshNormals(vertices,
		sizeof(vertices) / sizeof(vertices[0]),
		indices,
		sizeof(indices) / sizeof(indices[0]),
		normals_palm);
}

void drawThumbUp(int mirror) {
	glBegin(GL_TRIANGLES);
	int fCount = sizeof(indices_thumbUp) / sizeof(indices_thumbUp[0]);
	for (int i = 0; i < fCount; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint idx = indices_thumbUp[i][j];
			glNormal3fv(normals_thumbUp[idx]);
			GLfloat x = mirror * vertices_thumbUp[idx][0];
			GLfloat y = vertices_thumbUp[idx][1];
			GLfloat z = vertices_thumbUp[idx][2];
			glVertex3f(x, y, z);
		}
	}
	glEnd();
}

void drawThumbDown(int mirror) {
	glBegin(GL_TRIANGLES);
	int fCount = sizeof(indices_thumbDown) / sizeof(indices_thumbDown[0]);
	for (int i = 0; i < fCount; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint idx = indices_thumbDown[i][j];
			glNormal3fv(normals_thumbDown[idx]);
			GLfloat x = mirror * vertices_thumbDown[idx][0];
			GLfloat y = vertices_thumbDown[idx][1];
			GLfloat z = vertices_thumbDown[idx][2];
			glVertex3f(x, y, z);
		}
	}
	glEnd();
}

void drawShiZhiUp(int mirror) {
	glBegin(GL_TRIANGLES);
	int fCount = sizeof(indices_shizhiUp) / sizeof(indices_shizhiUp[0]);
	for (int i = 0; i < fCount; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint idx = indices_shizhiUp[i][j];
			glNormal3fv(normals_shizhiUp[idx]);
			GLfloat x = mirror * vertices_shizhiUp[idx][0];
			GLfloat y = vertices_shizhiUp[idx][1];
			GLfloat z = vertices_shizhiUp[idx][2];
			glVertex3f(x, y, z);
		}
	}
	glEnd();
}

void drawShiZhiMiddle(int mirror) {
	glBegin(GL_TRIANGLES);
	int fCount = sizeof(indices_shizhiMiddle) / sizeof(indices_shizhiMiddle[0]);
	for (int i = 0; i < fCount; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint idx = indices_shizhiMiddle[i][j];
			glNormal3fv(normals_shizhiMiddle[idx]);
			GLfloat x = mirror * vertices_shizhiMiddle[idx][0];
			GLfloat y = vertices_shizhiMiddle[idx][1];
			GLfloat z = vertices_shizhiMiddle[idx][2];
			glVertex3f(x, y, z);
		}
	}
	glEnd();
}

void drawShiZhiDown(int mirror) {
	glBegin(GL_TRIANGLES);
	int fCount = sizeof(indices_shizhiDown) / sizeof(indices_shizhiDown[0]);
	for (int i = 0; i < fCount; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint idx = indices_shizhiDown[i][j];
			glNormal3fv(normals_shizhiDown[idx]);
			GLfloat x = mirror * vertices_shizhiDown[idx][0];
			GLfloat y = vertices_shizhiDown[idx][1];
			GLfloat z = vertices_shizhiDown[idx][2];
			glVertex3f(x, y, z);
		}
	}
	glEnd();
}

void drawZhongZhiUp(int mirror) {
	glBegin(GL_TRIANGLES);
	int fCount = sizeof(indices_zhongzhiUp) / sizeof(indices_zhongzhiUp[0]);
	for (int i = 0; i < fCount; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint idx = indices_zhongzhiUp[i][j];
			glNormal3fv(normals_zhongzhiUp[idx]);
			GLfloat x = mirror * vertices_zhongzhiUp[idx][0];
			GLfloat y = vertices_zhongzhiUp[idx][1];
			GLfloat z = vertices_zhongzhiUp[idx][2];
			glVertex3f(x, y, z);
		}
	}
	glEnd();
}

void drawZhongZhiMiddle(int mirror) {
	glBegin(GL_TRIANGLES);
	int fCount = sizeof(indices_zhongzhiMiddle) / sizeof(indices_zhongzhiMiddle[0]);
	for (int i = 0; i < fCount; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint idx = indices_zhongzhiMiddle[i][j];
			glNormal3fv(normals_zhongzhiMiddle[idx]);
			GLfloat x = mirror * vertices_zhongzhiMiddle[idx][0];
			GLfloat y = vertices_zhongzhiMiddle[idx][1];
			GLfloat z = vertices_zhongzhiMiddle[idx][2];
			glVertex3f(x, y, z);
		}
	}
	glEnd();
}

void drawZhongZhiDown(int mirror) {
	glBegin(GL_TRIANGLES);
	int fCount = sizeof(indices_zhongzhiDown) / sizeof(indices_zhongzhiDown[0]);
	for (int i = 0; i < fCount; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint idx = indices_zhongzhiDown[i][j];
			glNormal3fv(normals_zhongzhiDown[idx]);
			GLfloat x = mirror * vertices_zhongzhiDown[idx][0];
			GLfloat y = vertices_zhongzhiDown[idx][1];
			GLfloat z = vertices_zhongzhiDown[idx][2];
			glVertex3f(x, y, z);
		}
	}
	glEnd();
}

void drawWuMingZhiUp(int mirror) {
	glBegin(GL_TRIANGLES);
	int fCount = sizeof(indices_wumingzhiUp) / sizeof(indices_wumingzhiUp[0]);
	for (int i = 0; i < fCount; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint idx = indices_wumingzhiUp[i][j];
			glNormal3fv(normals_wumingzhiUp[idx]);
			GLfloat x = mirror * vertices_wumingzhiUp[idx][0];
			GLfloat y = vertices_wumingzhiUp[idx][1];
			GLfloat z = vertices_wumingzhiUp[idx][2];
			glVertex3f(x, y, z);
		}
	}
	glEnd();
}

void drawWuMingZhiDown(int mirror) {
	glBegin(GL_TRIANGLES);
	int fCount = sizeof(indices_wumingzhiDown) / sizeof(indices_wumingzhiDown[0]);
	for (int i = 0; i < fCount; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint idx = indices_wumingzhiDown[i][j];
			glNormal3fv(normals_wumingzhiDown[idx]);
			GLfloat x = mirror * vertices_wumingzhiDown[idx][0];
			GLfloat y = vertices_wumingzhiDown[idx][1];
			GLfloat z = vertices_wumingzhiDown[idx][2];
			glVertex3f(x, y, z);
		}
	}
	glEnd();
}

void drawXiaoZhiUp(int mirror) {
	glBegin(GL_TRIANGLES);
	int fCount = sizeof(indices_xiaozhiUp) / sizeof(indices_xiaozhiUp[0]);
	for (int i = 0; i < fCount; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint idx = indices_xiaozhiUp[i][j];
			glNormal3fv(normals_xiaozhiUp[idx]);
			GLfloat x = mirror * vertices_xiaozhiUp[idx][0];
			GLfloat y = vertices_xiaozhiUp[idx][1];
			GLfloat z = vertices_xiaozhiUp[idx][2];
			glVertex3f(x, y, z);
		}
	}
	glEnd();
}

void drawXiaoZhiDown(int mirror) {
	glBegin(GL_TRIANGLES);
	int fCount = sizeof(indices_xiaozhiDown) / sizeof(indices_xiaozhiDown[0]);
	for (int i = 0; i < fCount; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint idx = indices_xiaozhiDown[i][j];
			glNormal3fv(normals_xiaozhiDown[idx]);
			GLfloat x = mirror * vertices_xiaozhiDown[idx][0];
			GLfloat y = vertices_xiaozhiDown[idx][1];
			GLfloat z = vertices_xiaozhiDown[idx][2];
			glVertex3f(x, y, z);
		}
	}
	glEnd();
}

void drawPalm(int mirror) {
	glBegin(GL_TRIANGLES);
	int fCount = sizeof(indices) / sizeof(indices[0]);
	for (int i = 0; i < fCount; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint idx = indices[i][j];
			glNormal3fv(normals_palm[idx]);
			GLfloat x = mirror * vertices[idx][0];
			GLfloat y = vertices[idx][1];
			GLfloat z = vertices[idx][2];
			glVertex3f(x, y, z);
		}
	}
	glEnd();
}

// ==================== Draw Hair, JinGuQuan, Face, Ear, Mouth, Nose ======================
// Hair
GLfloat vertices_hair[][3] = {
	{ -0.320415f, -0.043202f, 0.145075f },
	{ -0.399044f, -0.055729f, 0.084525f },
	{ -0.341509f, 0.009376f, 0.145147f },
	{ -0.367546f, -0.005192f, 0.125491f },
	{ -0.340284f, 0.046329f, 0.121246f },
	{ -0.319676f, -0.042204f, 0.130689f },
	{ -0.270128f, -0.027397f, 0.150200f },
	{ -0.382023f, -0.013577f, 0.096887f },
	{ -0.290787f, 0.020165f, 0.159619f },
	{ -0.341786f, 0.094218f, 0.128467f },
	{ -0.240113f, -0.017355f, 0.161221f },
	{ -0.285461f, 0.052629f, 0.150385f },
	{ -0.421916f, -0.018376f, 0.085857f },
	{ -0.355577f, -0.049411f, 0.108357f },
	{ -0.426560f, 0.034116f, 0.074497f },
	{ -0.401230f, 0.080140f, 0.084016f },
	{ -0.390454f, 0.020827f, 0.074528f },
	{ -0.447018f, 0.037150f, 0.048872f },
	{ -0.454679f, 0.057341f, 0.054795f },
	{ -0.426791f, -0.023628f, 0.061970f },
	{ -0.294627f, 0.060516f, 0.121324f },
	{ -0.358312f, 0.057754f, 0.086678f },
	{ -0.207096f, -0.010480f, 0.157728f },
	{ -0.159307f, -0.001954f, 0.165017f },
	{ -0.246186f, 0.038007f, 0.158917f },
	{ -0.247923f, 0.020174f, 0.151303f },
	{ -0.404182f, -0.056844f, 0.056134f },
	{ -0.318914f, 0.059441f, 0.101926f },
	{ -0.242730f, 0.065563f, 0.150468f },
	{ -0.377638f, 0.052334f, 0.068651f },
	{ -0.187490f, 0.024882f, 0.159728f },
	{ -0.424592f, -0.059393f, 0.043747f },
	{ -0.475803f, 0.019671f, 0.030295f },
	{ -0.260590f, 0.117493f, 0.121872f },
	{ -0.295571f, 0.115125f, 0.097368f },
	{ -0.167085f, 0.036097f, 0.163511f },
	{ -0.424360f, -0.004969f, 0.037480f },
	{ -0.145915f, 0.003139f, 0.148994f },
	{ -0.208933f, 0.077151f, 0.153093f },
	{ -0.413693f, 0.029662f, 0.038645f },
	{ -0.172469f, -0.003332f, 0.156600f },
	{ -0.273879f, 0.100943f, 0.114135f },
	{ -0.455476f, 0.002949f, 0.009724f },
	{ -0.333849f, 0.118962f, 0.058695f },
	{ -0.447245f, -0.033411f, -0.000889f },
	{ -0.355528f, 0.115592f, 0.044958f },
	{ -0.377928f, 0.034673f, 0.060052f },
	{ -0.413467f, -0.004856f, 0.021878f },
	{ -0.199378f, 0.075201f, 0.143152f },
	{ -0.176129f, 0.085519f, 0.153552f },
	{ -0.166891f, 0.097066f, 0.147220f },
	{ -0.342720f, 0.121058f, 0.026517f },
	{ -0.253071f, 0.131080f, 0.084156f },
	{ -0.307209f, 0.141897f, 0.055040f },
	{ -0.411185f, 0.166728f, -0.016604f },
	{ -0.463858f, -0.079961f, -0.059548f },
	{ -0.494195f, 0.054053f, -0.024922f },
	{ -0.437322f, -0.061326f, -0.011148f },
	{ -0.429013f, 0.036624f, 0.014122f },
	{ -0.124087f, 0.039032f, 0.145121f },
	{ -0.427358f, 0.027045f, -0.008164f },
	{ -0.112671f, 0.009739f, 0.141442f },
	{ -0.228190f, 0.153502f, 0.092805f },
	{ -0.396618f, 0.077668f, 0.006308f },
	{ -0.142091f, 0.081637f, 0.147243f },
	{ -0.187191f, 0.141748f, 0.123228f },
	{ -0.113247f, 0.054366f, 0.144027f },
	{ -0.466262f, -0.001487f, -0.037366f },
	{ -0.155502f, 0.129452f, 0.122716f },
	{ -0.493542f, 0.006513f, -0.041839f },
	{ -0.102086f, 0.071832f, 0.136118f },
	{ -0.342021f, 0.196647f, -0.010921f },
	{ -0.453631f, 0.113288f, -0.034151f },
	{ -0.035063f, 0.026882f, 0.101700f },
	{ -0.453322f, 0.096534f, -0.032900f },
	{ -0.450502f, -0.062708f, -0.027407f },
	{ -0.451150f, -0.035520f, -0.063386f },
	{ -0.411920f, 0.146568f, -0.019393f },
	{ -0.424628f, 0.030246f, -0.034165f },
	{ -0.442542f, -0.060065f, -0.049911f },
	{ -0.073740f, 0.017689f, 0.117355f },
	{ -0.288423f, 0.163399f, 0.019415f },
	{ -0.098761f, 0.076829f, 0.124316f },
	{ -0.098480f, 0.076534f, 0.111822f },
	{ -0.133802f, 0.109238f, 0.107109f },
	{ -0.432560f, 0.008264f, -0.057625f },
	{ -0.393914f, 0.093972f, -0.031676f },
	{ -0.131823f, 0.107370f, 0.107568f },
	{ -0.135084f, 0.110563f, 0.105159f },
	{ -0.136141f, 0.111633f, 0.105717f },
	{ -0.137039f, 0.112449f, 0.105355f },
	{ -0.131941f, 0.107642f, 0.106462f },
	{ -0.136214f, 0.111842f, 0.104806f },
	{ -0.153516f, 0.127311f, 0.095635f },
	{ -0.135524f, 0.111842f, 0.104484f },
	{ -0.134772f, 0.111892f, 0.104516f },
	{ -0.136078f, 0.112209f, 0.104311f },
	{ -0.136059f, 0.113288f, 0.103899f },
	{ -0.293675f, 0.216516f, 0.005197f },
	{ -0.450483f, -0.060011f, -0.079364f },
	{ -0.128486f, 0.143584f, 0.101926f },
	{ -0.332602f, 0.197736f, -0.026768f },
	{ -0.483663f, 0.012573f, -0.117733f },
	{ -0.240838f, 0.196143f, 0.044305f },
	{ -0.083926f, 0.101079f, 0.107976f },
	{ -0.356149f, 0.210775f, -0.024318f },
	{ -0.466089f, -0.023266f, -0.103991f },
	{ -0.417067f, 0.079763f, -0.050107f },
	{ -0.444429f, -0.012925f, -0.063331f },
	{ -0.201118f, 0.165185f, 0.046531f },
	{ -0.346978f, 0.129987f, -0.029802f },
	{ -0.432115f, 0.032070f, -0.073445f },
	{ -0.179427f, 0.187917f, 0.048682f },
	{ -0.138881f, 0.155757f, 0.081862f },
	{ -0.380001f, 0.089641f, -0.045608f },
	{ -0.455137f, 0.007244f, -0.108390f },
	{ -0.430528f, 0.101537f, -0.076030f },
	{ -0.058688f, 0.058802f, 0.111387f },
	{ -0.061064f, 0.075056f, 0.097168f },
	{ -0.364195f, 0.127792f, -0.036886f },
	{ -0.090566f, 0.134749f, 0.098125f },
	{ -0.299222f, 0.227791f, 0.004018f },
	{ -0.057558f, 0.027848f, 0.097645f },
	{ -0.388095f, 0.106938f, -0.083908f },
	{ -0.151674f, 0.191785f, 0.057557f },
	{ -0.452361f, -0.070124f, -0.109532f },
	{ -0.437000f, -0.056568f, -0.109677f },
	{ -0.032451f, 0.068920f, 0.103980f },
	{ -0.237923f, 0.196026f, 0.017646f },
	{ -0.038220f, 0.090122f, 0.088134f },
	{ -0.445994f, 0.135810f, -0.094653f },
	{ -0.412663f, 0.041585f, -0.109872f },
	{ -0.336049f, 0.149588f, -0.051499f },
	{ -0.464207f, -0.047058f, -0.141138f },
	{ -0.242190f, 0.189332f, -0.011094f },
	{ -0.390653f, 0.172697f, -0.087441f },
	{ -0.290745f, 0.170388f, -0.030124f },
	{ -0.471155f, 0.068398f, -0.112109f },
	{ -0.049068f, 0.081741f, 0.066124f },
	{ -0.439744f, -0.036064f, -0.130690f },
	{ -0.106812f, 0.161394f, 0.053226f },
	{ -0.382436f, 0.189630f, -0.096734f },
	{ -0.170097f, 0.211042f, 0.012966f },
	{ -0.316796f, 0.148428f, -0.057023f },
	{ -0.329908f, 0.169644f, -0.045318f },
	{ -0.328937f, 0.171163f, -0.044642f },
	{ -0.328243f, 0.171263f, -0.044564f },
	{ -0.471695f, -0.027025f, -0.150273f },
	{ -0.395900f, 0.160038f, -0.099905f },
	{ -0.240889f, 0.240000f, -0.035063f },
	{ -0.433091f, -0.004099f, -0.132500f },
	{ -0.033898f, 0.084557f, 0.056945f },
	{ -0.261098f, 0.185662f, -0.028714f },
	{ -0.101909f, 0.150678f, 0.041888f },
	{ -0.405239f, 0.082176f, -0.112340f },
	{ -0.424695f, 0.029462f, -0.131148f },
	{ -0.001202f, 0.079559f, 0.069503f },
	{ -0.052900f, 0.130300f, 0.058111f },
	{ -0.015833f, 0.078090f, 0.046187f },
	{ -0.430510f, 0.117170f, -0.166773f },
	{ -0.442333f, -0.085222f, -0.164137f },
	{ -0.380967f, 0.097618f, -0.104226f },
	{ -0.194620f, 0.215310f, -0.021743f },
	{ -0.311218f, 0.236970f, -0.097904f },
	{ -0.090249f, 0.176805f, 0.027515f },
	{ -0.396073f, 0.204330f, -0.097922f },
	{ -0.316923f, 0.176152f, -0.088172f },
	{ -0.431444f, 0.020727f, -0.173884f },
	{ -0.049376f, 0.126495f, 0.048554f },
	{ -0.424800f, 0.123324f, -0.163666f },
	{ -0.354620f, 0.133556f, -0.123819f },
	{ -0.248971f, 0.185798f, -0.037254f },
	{ -0.091863f, 0.180053f, 0.013147f },
	{ -0.428918f, -0.051357f, -0.168836f },
	{ -0.440814f, 0.076629f, -0.174133f },
	{ -0.407779f, 0.063767f, -0.164732f },
	{ -0.029657f, 0.126636f, 0.041638f },
	{ -0.055494f, 0.163358f, 0.033207f },
	{ -0.148899f, 0.177749f, -0.024986f },
	{ -0.276150f, 0.224729f, -0.079573f },
	{ -0.405910f, 0.153366f, -0.148872f },
	{ -0.457141f, 0.022754f, -0.187354f },
	{ -0.402894f, 0.118467f, -0.153716f },
	{ -0.149639f, 0.233628f, -0.053853f },
	{ -0.337699f, 0.160677f, -0.094626f },
	{ -0.235088f, 0.198307f, -0.057953f },
	{ -0.014314f, 0.118518f, 0.034599f },
	{ -0.420206f, -0.076083f, -0.179013f },
	{ -0.005153f, 0.058194f, 0.036935f },
	{ -0.085581f, 0.193142f, 0.000639f },
	{ -0.212956f, 0.186755f, -0.067019f },
	{ -0.190774f, 0.198121f, -0.051263f },
	{ 0.018467f, 0.082943f, 0.028268f },
	{ -0.405634f, 0.088362f, -0.177222f },
	{ -0.333127f, 0.168687f, -0.139666f },
	{ -0.359636f, 0.132010f, -0.151893f },
	{ -0.351215f, 0.208552f, -0.131919f },
	{ -0.005075f, 0.091400f, 0.012553f },
	{ -0.070584f, 0.194202f, -0.001270f },
	{ -0.302460f, 0.188021f, -0.114249f },
	{ -0.418568f, -0.049620f, -0.190652f },
	{ -0.420882f, -0.078660f, -0.211432f },
	{ -0.394399f, 0.034918f, -0.197521f },
	{ -0.272056f, 0.217106f, -0.094117f },
	{ -0.218507f, 0.189903f, -0.088371f },
	{ -0.365795f, 0.201645f, -0.179317f },
	{ -0.196932f, 0.246400f, -0.097060f },
	{ -0.009021f, 0.092956f, -0.006812f },
	{ -0.023615f, 0.135067f, -0.001851f },
	{ -0.133874f, 0.212331f, -0.068901f },
	{ -0.136282f, 0.194620f, -0.050166f },
	{ -0.261261f, 0.172197f, -0.134159f },
	{ -0.399556f, -0.031805f, -0.216497f },
	{ -0.096217f, 0.205014f, -0.034296f },
	{ -0.371678f, 0.048723f, -0.196378f },
	{ -0.359365f, 0.099959f, -0.171181f },
	{ -0.402808f, -0.011755f, -0.216430f },
	{ -0.397938f, 0.007230f, -0.204021f },
	{ -0.188215f, 0.238585f, -0.092344f },
	{ -0.064098f, 0.180152f, -0.032428f },
	{ -0.242028f, 0.193903f, -0.115461f },
	{ 0.028164f, 0.059676f, 0.008852f },
	{ 0.034196f, 0.035870f, 0.000172f },
	{ -0.370753f, 0.087432f, -0.186061f },
	{ -0.339218f, 0.117728f, -0.187758f },
	{ -0.199418f, 0.205273f, -0.101528f },
	{ -0.246780f, 0.241352f, -0.130821f },
	{ -0.433240f, -0.017075f, -0.239419f },
	{ 0.006653f, 0.097600f, -0.034577f },
	{ -0.027502f, 0.134613f, -0.030727f },
	{ -0.283126f, 0.157557f, -0.166569f },
	{ -0.073908f, 0.165336f, -0.049327f },
	{ -0.393252f, 0.018527f, -0.238471f },
	{ 0.032227f, 0.055831f, -0.006327f },
	{ -0.281280f, 0.153861f, -0.147557f },
	{ 0.018962f, 0.061672f, -0.016477f },
	{ -0.406881f, 0.056918f, -0.239070f },
	{ 0.025483f, 0.037920f, -0.036596f },
	{ -0.238231f, 0.178351f, -0.133293f },
	{ -0.111414f, 0.205609f, -0.097628f },
	{ -0.345156f, 0.175503f, -0.182252f },
	{ -0.000953f, 0.124282f, -0.044424f },
	{ -0.167835f, 0.195087f, -0.111279f },
	{ -0.062679f, 0.181699f, -0.060937f },
	{ 0.030385f, 0.068979f, -0.024954f },
	{ -0.420424f, 0.025154f, -0.255374f },
	{ -0.315626f, 0.162024f, -0.172261f },
	{ -0.341532f, 0.119701f, -0.209387f },
	{ -0.109995f, 0.216566f, -0.096553f },
	{ -0.175458f, 0.211568f, -0.135243f },
	{ -0.217401f, 0.184420f, -0.154369f },
	{ -0.410581f, 0.083691f, -0.239193f },
	{ -0.377560f, -0.043434f, -0.234557f },
	{ -0.352562f, 0.046773f, -0.235142f },
	{ -0.240354f, 0.202230f, -0.169635f },
	{ -0.384540f, -0.056977f, -0.250984f },
	{ -0.386576f, 0.146432f, -0.218766f },
	{ -0.302568f, 0.105183f, -0.206375f },
	{ 0.026300f, 0.039086f, -0.083191f },
	{ -0.372395f, -0.045906f, -0.242095f },
	{ -0.375392f, -0.044473f, -0.237863f },
	{ -0.375324f, -0.044282f, -0.237850f },
	{ -0.375387f, -0.044132f, -0.237923f },
	{ 0.015274f, 0.041607f, -0.050452f },
	{ -0.295403f, 0.133044f, -0.200048f },
	{ 0.016925f, 0.086317f, -0.046687f },
	{ -0.011806f, 0.143163f, -0.077201f },
	{ -0.359991f, 0.119370f, -0.222467f },
	{ -0.052955f, 0.189930f, -0.072743f },
	{ -0.269529f, 0.144786f, -0.185717f },
	{ -0.277652f, 0.200770f, -0.189228f },
	{ -0.350408f, -0.003129f, -0.259842f },
	{ -0.275280f, 0.222661f, -0.183599f },
	{ -0.370322f, -0.043842f, -0.255728f },
	{ -0.119139f, 0.174406f, -0.125874f },
	{ -0.334434f, 0.029358f, -0.248939f },
	{ -0.025248f, 0.165707f, -0.074547f },
	{ -0.075830f, 0.188329f, -0.104158f },
	{ -0.306111f, 0.171281f, -0.239546f },
	{ -0.221908f, 0.186061f, -0.186619f },
	{ -0.298283f, 0.113107f, -0.228670f },
	{ -0.301435f, 0.187372f, -0.239002f },
	{ -0.367156f, -0.017529f, -0.266105f },
	{ -0.317899f, 0.053848f, -0.254409f },
	{ -0.357823f, -0.042758f, -0.265234f },
	{ -0.143652f, 0.188551f, -0.165816f },
	{ -0.329277f, 0.094952f, -0.234752f },
	{ -0.239860f, 0.148917f, -0.210198f },
	{ 0.012199f, 0.088403f, -0.094938f },
	{ -0.164392f, 0.164772f, -0.179871f },
	{ -0.341704f, 0.137098f, -0.269538f },
	{ -0.362213f, -0.035003f, -0.284732f },
	{ -0.336992f, -0.038808f, -0.281366f },
	{ -0.012114f, 0.115837f, -0.102190f },
	{ -0.097959f, 0.169476f, -0.135012f },
	{ -0.182351f, 0.138232f, -0.236753f },
	{ -0.072062f, 0.152899f, -0.124649f },
	{ -0.345500f, 0.048955f, -0.288024f },
	{ 0.019180f, 0.036442f, -0.102113f },
	{ -0.160464f, 0.167417f, -0.203386f },
	{ -0.316002f, 0.061522f, -0.266781f },
	{ 0.025483f, 0.029181f, -0.144849f },
	{ -0.371547f, -0.016653f, -0.289533f },
	{ -0.372562f, -0.014290f, -0.289820f },
	{ -0.379184f, 0.002763f, -0.304482f },
	{ -0.371379f, -0.017333f, -0.291403f },
	{ 0.003967f, 0.111796f, -0.125379f },
	{ -0.340239f, -0.008512f, -0.281352f },
	{ -0.103696f, 0.182588f, -0.155929f },
	{ -0.118345f, 0.145815f, -0.195327f },
	{ -0.370530f, 0.058638f, -0.299217f },
	{ -0.347627f, 0.084466f, -0.314319f },
	{ -0.017012f, 0.128980f, -0.120299f },
	{ -0.266286f, 0.099423f, -0.258114f },
	{ -0.304370f, 0.102054f, -0.276269f },
	{ -0.285426f, 0.172537f, -0.246150f },
	{ -0.322819f, -0.003650f, -0.292877f },
	{ 0.004471f, 0.105002f, -0.137071f },
	{ -0.173385f, 0.160441f, -0.214430f },
	{ -0.068375f, 0.148513f, -0.176261f },
	{ -0.033639f, 0.147743f, -0.146663f },
	{ 0.008702f, 0.071654f, -0.140114f },
	{ -0.194996f, 0.127542f, -0.234036f },
	{ -0.258127f, -0.025007f, -0.315531f },
	{ -0.209617f, 0.081468f, -0.285398f },
	{ -0.048910f, 0.154419f, -0.166719f },
	{ -0.319672f, 0.015353f, -0.302401f },
	{ -0.285226f, 0.047540f, -0.283929f },
	{ -0.283833f, -0.030432f, -0.298283f },
	{ -0.289035f, 0.039671f, -0.304043f },
	{ -0.301035f, 0.026691f, -0.309208f },
	{ -0.024709f, 0.119157f, -0.171875f },
	{ -0.146709f, 0.142346f, -0.225945f },
	{ -0.258222f, 0.029898f, -0.288554f },
	{ 0.006857f, 0.032841f, -0.157584f },
	{ -0.059776f, 0.144668f, -0.183976f },
	{ -0.204597f, 0.115365f, -0.272404f },
	{ -0.251936f, 0.059295f, -0.291362f },
	{ -0.008523f, 0.082439f, -0.179399f },
	{ -0.090231f, 0.127456f, -0.200488f },
	{ -0.088752f, 0.127814f, -0.202280f },
	{ -0.089133f, 0.128023f, -0.202198f },
	{ -0.292432f, 0.053935f, -0.333781f },
	{ -0.003656f, 0.045309f, -0.175857f },
	{ -0.058878f, 0.104330f, -0.201296f },
	{ -0.120476f, 0.129252f, -0.233546f },
	{ -0.257194f, 0.000109f, -0.323046f },
	{ -0.086452f, 0.132386f, -0.218194f },
	{ -0.213731f, 0.061323f, -0.282056f },
	{ -0.036102f, 0.090249f, -0.212234f },
	{ -0.243397f, 0.008219f, -0.312719f },
	{ -0.267134f, 0.094412f, -0.334040f },
	{ -0.071672f, 0.095610f, -0.242009f },
	{ -0.211223f, 0.118231f, -0.307566f },
	{ -0.248381f, 0.041576f, -0.326288f },
	{ -0.145216f, 0.093147f, -0.254223f },
	{ -0.022586f, 0.026931f, -0.203064f },
	{ -0.105097f, 0.093732f, -0.244562f },
	{ -0.226548f, -0.023170f, -0.310084f },
	{ -0.154147f, 0.085826f, -0.273647f },
	{ -0.218847f, 0.059685f, -0.324297f },
	{ -0.188506f, 0.031684f, -0.311879f },
	{ -0.037611f, 0.042596f, -0.236272f },
	{ -0.025983f, 0.025815f, -0.220598f },
	{ -0.046161f, 0.056610f, -0.231274f },
	{ -0.209908f, -0.019560f, -0.326319f },
	{ -0.097115f, 0.105283f, -0.268005f },
	{ -0.140858f, 0.133710f, -0.281307f },
	{ -0.212915f, 0.018904f, -0.336588f },
	{ -0.050097f, 0.014019f, -0.261098f },
	{ -0.148904f, 0.093374f, -0.295702f },
	{ -0.186207f, 0.085414f, -0.311536f },
	{ -0.118077f, 0.061363f, -0.280577f },
	{ -0.169363f, 0.091360f, -0.310097f },
	{ -0.158949f, -0.008082f, -0.307068f },
	{ -0.063831f, 0.013530f, -0.257288f },
	{ -0.086117f, 0.058638f, -0.277547f },
	{ -0.186647f, -0.014930f, -0.322801f },
	{ -0.143284f, 0.020260f, -0.314302f },
	{ -0.105959f, 0.000245f, -0.287475f },
	{ -0.119701f, 0.032560f, -0.302528f },
};

GLuint indices_hair[][3] = {
	{ 5, 3, 7 },
	{ 1, 6, 14 },
	{ 9, 12, 10 },
	{ 14, 2, 1 },
	{ 13, 8, 15 },
	{ 13, 15, 19 },
	{ 16, 3, 5 },
	{ 20, 2, 18 },
	{ 17, 8, 16 },
	{ 28, 5, 10 },
	{ 2, 20, 27 },
	{ 16, 5, 22 },
	{ 21, 26, 25 },
	{ 32, 2, 27 },
	{ 22, 5, 28 },
	{ 21, 25, 29 },
	{ 23, 11, 24 },
	{ 19, 15, 17 },
	{ 33, 32, 37 },
	{ 29, 36, 39 },
	{ 29, 35, 21 },
	{ 31, 36, 29 },
	{ 42, 29, 34 },
	{ 29, 42, 35 },
	{ 40, 17, 47 },
	{ 28, 21, 44 },
	{ 30, 22, 55 },
	{ 44, 21, 35 },
	{ 28, 44, 52 },
	{ 52, 46, 28 },
	{ 38, 41, 24 },
	{ 33, 43, 45 },
	{ 47, 30, 55 },
	{ 48, 37, 40 },
	{ 42, 34, 54 },
	{ 76, 32, 58 },
	{ 48, 61, 57 },
	{ 45, 43, 57 },
	{ 50, 51, 63 },
	{ 47, 55, 64 },
	{ 48, 40, 61 },
	{ 55, 22, 46 },
	{ 49, 50, 63 },
	{ 51, 65, 66 },
	{ 38, 24, 62 },
	{ 75, 40, 47 },
	{ 49, 63, 53 },
	{ 68, 58, 45 },
	{ 63, 51, 66 },
	{ 72, 44, 35 },
	{ 59, 40, 75 },
	{ 70, 58, 68 },
	{ 76, 58, 70 },
	{ 65, 71, 69 },
	{ 75, 47, 73 },
	{ 24, 74, 62 },
	{ 54, 34, 102 },
	{ 55, 78, 64 },
	{ 69, 71, 83 },
	{ 61, 75, 79 },
	{ 100, 76, 80 },
	{ 100, 56, 76 },
	{ 62, 74, 81 },
	{ 78, 87, 64 },
	{ 80, 77, 103 },
	{ 89, 84, 96 },
	{ 96, 84, 101 },
	{ 97, 98, 95 },
	{ 95, 98, 96 },
	{ 98, 96, 101 },
	{ 94, 98, 101 },
	{ 106, 44, 72 },
	{ 53, 63, 99 },
	{ 52, 44, 106 },
	{ 117, 79, 108 },
	{ 82, 53, 99 },
	{ 86, 79, 112 },
	{ 110, 94, 101 },
	{ 63, 66, 99 },
	{ 99, 66, 104 },
	{ 103, 77, 109 },
	{ 52, 106, 111 },
	{ 110, 101, 113 },
	{ 105, 121, 114 },
	{ 108, 115, 117 },
	{ 116, 109, 86 },
	{ 112, 79, 117 },
	{ 109, 116, 103 },
	{ 123, 81, 74 },
	{ 123, 118, 119 },
	{ 114, 121, 125 },
	{ 56, 100, 126 },
	{ 150, 110, 113 },
	{ 100, 127, 126 },
	{ 99, 104, 129 },
	{ 117, 115, 131 },
	{ 115, 120, 136 },
	{ 137, 82, 99 },
	{ 99, 122, 137 },
	{ 113, 114, 125 },
	{ 119, 118, 130 },
	{ 116, 86, 138 },
	{ 86, 112, 138 },
	{ 136, 124, 115 },
	{ 112, 117, 131 },
	{ 111, 106, 133 },
	{ 138, 112, 132 },
	{ 113, 125, 150 },
	{ 136, 111, 142 },
	{ 126, 127, 148 },
	{ 139, 119, 152 },
	{ 111, 133, 142 },
	{ 119, 130, 152 },
	{ 124, 136, 149 },
	{ 134, 126, 148 },
	{ 110, 150, 135 },
	{ 139, 158, 154 },
	{ 162, 124, 149 },
	{ 143, 150, 125 },
	{ 166, 136, 142 },
	{ 130, 157, 159 },
	{ 136, 166, 149 },
	{ 144, 137, 164 },
	{ 140, 151, 182 },
	{ 172, 135, 150 },
	{ 167, 144, 164 },
	{ 168, 151, 156 },
	{ 168, 156, 175 },
	{ 160, 132, 155 },
	{ 164, 137, 153 },
	{ 155, 170, 160 },
	{ 156, 132, 176 },
	{ 132, 160, 176 },
	{ 181, 162, 171 },
	{ 186, 172, 150 },
	{ 173, 169, 178 },
	{ 155, 162, 170 },
	{ 154, 165, 184 },
	{ 179, 154, 184 },
	{ 183, 162, 181 },
	{ 156, 176, 175 },
	{ 180, 172, 186 },
	{ 167, 197, 185 },
	{ 164, 172, 180 },
	{ 177, 159, 187 },
	{ 182, 151, 168 },
	{ 164, 200, 167 },
	{ 174, 182, 188 },
	{ 189, 193, 198 },
	{ 171, 185, 195 },
	{ 180, 186, 191 },
	{ 190, 177, 199 },
	{ 197, 167, 200 },
	{ 206, 171, 195 },
	{ 185, 197, 195 },
	{ 196, 171, 206 },
	{ 211, 179, 184 },
	{ 184, 190, 199 },
	{ 191, 192, 207 },
	{ 191, 207, 205 },
	{ 204, 191, 205 },
	{ 219, 192, 210 },
	{ 188, 201, 228 },
	{ 201, 213, 228 },
	{ 226, 205, 207 },
	{ 202, 188, 228 },
	{ 216, 196, 225 },
	{ 221, 205, 227 },
	{ 225, 196, 206 },
	{ 217, 218, 233 },
	{ 224, 216, 257 },
	{ 218, 237, 233 },
	{ 246, 217, 233 },
	{ 257, 216, 225 },
	{ 239, 227, 251 },
	{ 237, 218, 203 },
	{ 252, 203, 215 },
	{ 215, 224, 257 },
	{ 232, 244, 249 },
	{ 212, 239, 273 },
	{ 249, 240, 232 },
	{ 217, 246, 274 },
	{ 261, 253, 263 },
	{ 253, 213, 263 },
	{ 261, 263, 260 },
	{ 260, 263, 213 },
	{ 249, 244, 269 },
	{ 231, 235, 271 },
	{ 235, 212, 273 },
	{ 235, 273, 271 },
	{ 256, 260, 274 },
	{ 256, 274, 285 },
	{ 287, 248, 258 },
	{ 281, 258, 279 },
	{ 258, 265, 279 },
	{ 279, 265, 282 },
	{ 264, 238, 259 },
	{ 287, 258, 291 },
	{ 291, 258, 281 },
	{ 256, 285, 293 },
	{ 305, 283, 272 },
	{ 311, 276, 298 },
	{ 312, 276, 284 },
	{ 294, 289, 313 },
	{ 297, 294, 295 },
	{ 303, 304, 306 },
	{ 298, 276, 312 },
	{ 283, 306, 292 },
	{ 292, 306, 305 },
	{ 301, 287, 291 },
	{ 305, 272, 308 },
	{ 314, 281, 279 },
	{ 293, 329, 324 },
	{ 329, 331, 343 },
	{ 331, 330, 343 },
	{ 337, 323, 356 },
	{ 338, 352, 334 },
	{ 357, 335, 364 },
	{ 352, 338, 349 },
	{ 349, 325, 354 },
	{ 324, 359, 366 },
	{ 325, 360, 354 },
	{ 349, 354, 362 },
	{ 360, 356, 368 },
	{ 354, 360, 371 },
	{ 356, 358, 368 },
	{ 358, 365, 363 },
	{ 376, 364, 370 },
	{ 375, 380, 378 },
	{ 380, 376, 370 },
	{ 378, 380, 370 },
	{ 6, 3, 4 },
	{ 14, 6, 4 },
	{ 16, 4, 3 },
	{ 6, 7, 3 },
	{ 14, 8, 13 },
	{ 16, 8, 4 },
	{ 2, 14, 13 },
	{ 8, 14, 4 },
	{ 5, 7, 9 },
	{ 10, 5, 9 },
	{ 7, 11, 9 },
	{ 23, 12, 9 },
	{ 12, 21, 10 },
	{ 13, 18, 2 },
	{ 17, 15, 8 },
	{ 11, 23, 9 },
	{ 28, 10, 21 },
	{ 26, 12, 23 },
	{ 13, 19, 18 },
	{ 26, 21, 12 },
	{ 26, 23, 25 },
	{ 23, 31, 25 },
	{ 37, 27, 20 },
	{ 18, 37, 20 },
	{ 27, 37, 32 },
	{ 16, 22, 30 },
	{ 41, 31, 23 },
	{ 29, 39, 34 },
	{ 24, 41, 23 },
	{ 16, 47, 17 },
	{ 41, 38, 31 },
	{ 16, 30, 47 },
	{ 40, 19, 17 },
	{ 18, 19, 40 },
	{ 33, 48, 43 },
	{ 28, 46, 22 },
	{ 45, 32, 33 },
	{ 37, 48, 33 },
	{ 38, 36, 31 },
	{ 39, 53, 34 },
	{ 18, 40, 37 },
	{ 36, 49, 39 },
	{ 53, 39, 49 },
	{ 48, 57, 43 },
	{ 58, 32, 45 },
	{ 49, 60, 50 },
	{ 36, 60, 49 },
	{ 67, 51, 50 },
	{ 59, 61, 40 },
	{ 38, 62, 36 },
	{ 35, 42, 54 },
	{ 62, 60, 36 },
	{ 60, 67, 50 },
	{ 67, 65, 51 },
	{ 65, 69, 66 },
	{ 57, 68, 45 },
	{ 47, 64, 73 },
	{ 75, 61, 59 },
	{ 61, 79, 57 },
	{ 77, 76, 70 },
	{ 67, 71, 65 },
	{ 57, 86, 109 },
	{ 57, 79, 86 },
	{ 77, 80, 76 },
	{ 81, 60, 62 },
	{ 109, 68, 57 },
	{ 69, 104, 66 },
	{ 81, 67, 60 },
	{ 81, 71, 67 },
	{ 53, 82, 102 },
	{ 73, 79, 75 },
	{ 84, 69, 83 },
	{ 84, 88, 69 },
	{ 54, 102, 35 },
	{ 64, 87, 73 },
	{ 85, 89, 69 },
	{ 52, 55, 46 },
	{ 88, 85, 92 },
	{ 70, 68, 109 },
	{ 73, 108, 79 },
	{ 105, 101, 84 },
	{ 70, 109, 77 },
	{ 35, 102, 72 },
	{ 111, 55, 52 },
	{ 81, 123, 71 },
	{ 123, 83, 71 },
	{ 107, 100, 80 },
	{ 110, 69, 94 },
	{ 69, 129, 104 },
	{ 103, 107, 80 },
	{ 73, 87, 115 },
	{ 123, 84, 83 },
	{ 108, 73, 115 },
	{ 78, 115, 87 },
	{ 105, 114, 101 },
	{ 55, 120, 78 },
	{ 110, 129, 69 },
	{ 113, 101, 114 },
	{ 84, 119, 105 },
	{ 111, 120, 55 },
	{ 78, 120, 115 },
	{ 123, 119, 84 },
	{ 74, 128, 118 },
	{ 123, 74, 118 },
	{ 72, 102, 106 },
	{ 107, 127, 100 },
	{ 119, 121, 105 },
	{ 82, 137, 102 },
	{ 129, 122, 99 },
	{ 128, 130, 118 },
	{ 115, 124, 131 },
	{ 107, 140, 127 },
	{ 106, 102, 133 },
	{ 111, 136, 120 },
	{ 135, 129, 110 },
	{ 131, 132, 112 },
	{ 103, 140, 107 },
	{ 139, 121, 119 },
	{ 121, 141, 125 },
	{ 122, 129, 135 },
	{ 139, 141, 121 },
	{ 133, 102, 145 },
	{ 137, 122, 153 },
	{ 145, 144, 133 },
	{ 146, 147, 145 },
	{ 145, 147, 144 },
	{ 141, 143, 125 },
	{ 103, 151, 140 },
	{ 103, 116, 151 },
	{ 128, 157, 130 },
	{ 102, 137, 144 },
	{ 139, 154, 141 },
	{ 116, 138, 151 },
	{ 122, 135, 153 },
	{ 138, 132, 156 },
	{ 124, 162, 131 },
	{ 131, 162, 155 },
	{ 133, 185, 142 },
	{ 131, 155, 132 },
	{ 153, 135, 172 },
	{ 152, 130, 159 },
	{ 144, 185, 133 },
	{ 139, 152, 158 },
	{ 141, 163, 143 },
	{ 138, 156, 151 },
	{ 152, 169, 158 },
	{ 149, 171, 162 },
	{ 149, 166, 171 },
	{ 148, 140, 174 },
	{ 163, 150, 143 },
	{ 173, 165, 158 },
	{ 173, 158, 169 },
	{ 152, 177, 169 },
	{ 166, 142, 171 },
	{ 141, 154, 179 },
	{ 159, 177, 152 },
	{ 182, 174, 140 },
	{ 177, 178, 169 },
	{ 141, 179, 163 },
	{ 142, 185, 171 },
	{ 164, 153, 172 },
	{ 148, 188, 161 },
	{ 148, 174, 188 },
	{ 150, 163, 192 },
	{ 183, 170, 162 },
	{ 189, 187, 159 },
	{ 173, 184, 165 },
	{ 192, 163, 179 },
	{ 177, 190, 178 },
	{ 191, 186, 150 },
	{ 178, 190, 173 },
	{ 171, 196, 181 },
	{ 150, 192, 191 },
	{ 194, 176, 160 },
	{ 173, 190, 184 },
	{ 204, 164, 180 },
	{ 187, 199, 177 },
	{ 188, 182, 201 },
	{ 187, 189, 198 },
	{ 204, 180, 191 },
	{ 209, 199, 187 },
	{ 175, 176, 203 },
	{ 170, 183, 216 },
	{ 160, 170, 194 },
	{ 198, 209, 187 },
	{ 194, 215, 176 },
	{ 183, 181, 216 },
	{ 193, 208, 198 },
	{ 175, 218, 168 },
	{ 209, 198, 208 },
	{ 214, 199, 209 },
	{ 179, 211, 210 },
	{ 179, 210, 192 },
	{ 182, 213, 201 },
	{ 164, 212, 200 },
	{ 182, 168, 218 },
	{ 164, 204, 221 },
	{ 192, 219, 207 },
	{ 214, 184, 199 },
	{ 170, 224, 194 },
	{ 220, 214, 209 },
	{ 205, 221, 204 },
	{ 175, 203, 218 },
	{ 212, 164, 221 },
	{ 170, 216, 224 },
	{ 196, 216, 181 },
	{ 176, 215, 203 },
	{ 182, 217, 213 },
	{ 182, 218, 217 },
	{ 208, 193, 229 },
	{ 234, 236, 222 },
	{ 194, 224, 215 },
	{ 209, 208, 230 },
	{ 184, 214, 232 },
	{ 211, 184, 232 },
	{ 226, 227, 205 },
	{ 220, 232, 214 },
	{ 230, 220, 209 },
	{ 197, 200, 235 },
	{ 200, 212, 235 },
	{ 231, 206, 195 },
	{ 197, 235, 195 },
	{ 245, 229, 193 },
	{ 236, 245, 222 },
	{ 232, 240, 211 },
	{ 206, 241, 225 },
	{ 235, 231, 195 },
	{ 207, 243, 226 },
	{ 212, 221, 239 },
	{ 241, 206, 247 },
	{ 239, 221, 227 },
	{ 232, 220, 230 },
	{ 226, 243, 227 },
	{ 240, 210, 211 },
	{ 229, 230, 208 },
	{ 247, 206, 231 },
	{ 229, 242, 230 },
	{ 230, 244, 232 },
	{ 207, 219, 243 },
	{ 228, 213, 256 },
	{ 252, 237, 203 },
	{ 243, 250, 227 },
	{ 217, 274, 213 },
	{ 245, 266, 229 },
	{ 256, 213, 253 },
	{ 215, 257, 254 },
	{ 254, 252, 215 },
	{ 240, 219, 210 },
	{ 241, 258, 225 },
	{ 242, 244, 230 },
	{ 257, 248, 268 },
	{ 251, 255, 239 },
	{ 263, 262, 261 },
	{ 239, 255, 273 },
	{ 251, 227, 250 },
	{ 229, 267, 242 },
	{ 241, 247, 270 },
	{ 242, 269, 244 },
	{ 295, 250, 243 },
	{ 253, 260, 256 },
	{ 247, 231, 270 },
	{ 274, 260, 213 },
	{ 258, 248, 225 },
	{ 238, 266, 245 },
	{ 237, 252, 254 },
	{ 243, 219, 275 },
	{ 229, 266, 267 },
	{ 237, 272, 233 },
	{ 268, 248, 287 },
	{ 241, 265, 258 },
	{ 238, 264, 266 },
	{ 277, 269, 242 },
	{ 219, 240, 275 },
	{ 249, 278, 240 },
	{ 242, 267, 277 },
	{ 257, 276, 254 },
	{ 251, 250, 286 },
	{ 275, 295, 243 },
	{ 249, 269, 277 },
	{ 246, 283, 274 },
	{ 275, 240, 278 },
	{ 273, 255, 280 },
	{ 257, 268, 276 },
	{ 294, 266, 264 },
	{ 274, 283, 285 },
	{ 277, 278, 249 },
	{ 278, 277, 267 },
	{ 246, 233, 272 },
	{ 237, 254, 276 },
	{ 237, 276, 272 },
	{ 268, 287, 284 },
	{ 294, 267, 266 },
	{ 246, 272, 283 },
	{ 268, 284, 276 },
	{ 270, 271, 288 },
	{ 278, 297, 275 },
	{ 288, 282, 270 },
	{ 289, 294, 264 },
	{ 259, 289, 264 },
	{ 273, 280, 319 },
	{ 292, 285, 283 },
	{ 251, 290, 255 },
	{ 251, 286, 290 },
	{ 278, 267, 297 },
	{ 309, 250, 295 },
	{ 267, 294, 297 },
	{ 295, 275, 297 },
	{ 292, 293, 285 },
	{ 290, 300, 255 },
	{ 301, 284, 287 },
	{ 299, 322, 259 },
	{ 271, 273, 296 },
	{ 250, 309, 286 },
	{ 304, 303, 283 },
	{ 305, 304, 283 },
	{ 259, 307, 289 },
	{ 286, 310, 290 },
	{ 273, 319, 296 },
	{ 308, 272, 311 },
	{ 299, 259, 302 },
	{ 292, 305, 293 },
	{ 282, 316, 279 },
	{ 305, 308, 293 },
	{ 284, 301, 312 },
	{ 281, 314, 291 },
	{ 300, 319, 280 },
	{ 318, 307, 259 },
	{ 286, 309, 320 },
	{ 291, 314, 315 },
	{ 313, 309, 295 },
	{ 320, 309, 326 },
	{ 289, 307, 313 },
	{ 311, 317, 308 },
	{ 271, 323, 288 },
	{ 315, 328, 301 },
	{ 311, 298, 317 },
	{ 307, 309, 313 },
	{ 271, 296, 323 },
	{ 321, 326, 309 },
	{ 317, 293, 308 },
	{ 322, 318, 259 },
	{ 298, 327, 317 },
	{ 307, 321, 309 },
	{ 282, 288, 323 },
	{ 301, 328, 312 },
	{ 312, 327, 298 },
	{ 316, 325, 279 },
	{ 335, 299, 302 },
	{ 318, 321, 307 },
	{ 310, 286, 336 },
	{ 317, 329, 293 },
	{ 310, 300, 290 },
	{ 325, 316, 337 },
	{ 337, 316, 282 },
	{ 279, 325, 314 },
	{ 317, 327, 329 },
	{ 318, 326, 321 },
	{ 336, 286, 320 },
	{ 335, 322, 299 },
	{ 331, 327, 312 },
	{ 314, 325, 349 },
	{ 312, 328, 330 },
	{ 326, 318, 332 },
	{ 319, 300, 346 },
	{ 327, 331, 329 },
	{ 330, 328, 334 },
	{ 312, 330, 331 },
	{ 315, 338, 328 },
	{ 314, 349, 315 },
	{ 322, 332, 318 },
	{ 319, 333, 296 },
	{ 326, 332, 320 },
	{ 337, 282, 323 },
	{ 310, 348, 300 },
	{ 339, 322, 335 },
	{ 332, 336, 320 },
	{ 340, 348, 310 },
	{ 328, 338, 334 },
	{ 339, 332, 322 },
	{ 345, 340, 310 },
	{ 345, 341, 340 },
	{ 323, 296, 356 },
	{ 345, 348, 341 },
	{ 310, 336, 345 },
	{ 338, 315, 349 },
	{ 344, 339, 335 },
	{ 300, 348, 346 },
	{ 334, 343, 330 },
	{ 345, 336, 332 },
	{ 296, 333, 346 },
	{ 345, 332, 339 },
	{ 329, 347, 324 },
	{ 344, 345, 339 },
	{ 350, 348, 345 },
	{ 329, 343, 347 },
	{ 334, 351, 343 },
	{ 344, 350, 345 },
	{ 357, 344, 335 },
	{ 296, 346, 356 },
	{ 343, 351, 347 },
	{ 337, 360, 325 },
	{ 356, 346, 358 },
	{ 347, 359, 324 },
	{ 360, 337, 356 },
	{ 346, 353, 358 },
	{ 365, 344, 357 },
	{ 347, 351, 359 },
	{ 365, 350, 344 },
	{ 361, 352, 349 },
	{ 334, 352, 355 },
	{ 363, 357, 364 },
	{ 346, 348, 353 },
	{ 357, 363, 365 },
	{ 362, 361, 349 },
	{ 348, 350, 353 },
	{ 355, 366, 351 },
	{ 358, 353, 365 },
	{ 365, 353, 350 },
	{ 363, 367, 358 },
	{ 355, 352, 369 },
	{ 358, 367, 368 },
	{ 363, 364, 376 },
	{ 354, 371, 374 },
	{ 366, 355, 378 },
	{ 373, 371, 360 },
	{ 369, 352, 361 },
	{ 354, 374, 372 },
	{ 355, 369, 378 },
	{ 361, 362, 375 },
	{ 360, 368, 373 },
	{ 354, 372, 362 },
	{ 377, 363, 376 },
	{ 379, 380, 375 },
	{ 373, 377, 376 },
	{ 369, 375, 378 },
	{ 381, 376, 380 },
	{ 371, 373, 376 },
	{ 362, 379, 375 },
	{ 361, 375, 369 },
	{ 379, 381, 380 },
	{ 363, 377, 367 },
	{ 368, 367, 377 },
	{ 372, 374, 381 },
	{ 362, 372, 379 },
	{ 376, 381, 371 },
	{ 372, 381, 379 },
	{ 381, 374, 371 },
	{ 29, 25, 31 },
	{ 102, 34, 53 },
	{ 84, 92, 88 },
	{ 92, 84, 89 },
	{ 88, 92, 89 },
	{ 88, 89, 85 },
	{ 85, 69, 88 },
	{ 94, 69, 91 },
	{ 90, 91, 93 },
	{ 95, 93, 97 },
	{ 90, 69, 89 },
	{ 90, 89, 96 },
	{ 91, 69, 90 },
	{ 91, 90, 96 },
	{ 94, 91, 96 },
	{ 98, 94, 96 },
	{ 97, 96, 98 },
	{ 95, 96, 97 },
	{ 127, 140, 148 },
	{ 158, 165, 154 },
	{ 185, 144, 167 },
	{ 225, 248, 257 },
	{ 253, 261, 260 },
	{ 223, 259, 238 },
	{ 270, 231, 271 },
	{ 282, 265, 270 },
	{ 311, 272, 276 },
	{ 306, 283, 303 },
	{ 303, 304, 305 },
	{ 306, 303, 305 },
	{ 295, 294, 313 },
	{ 340, 341, 342 },
	{ 348, 340, 341 },
	{ 334, 355, 351 },
	{ 359, 351, 366 },
	{ 145, 102, 147 },
	{ 102, 144, 147 },
	{ 241, 270, 265 },
	{ 280, 255, 300 },
	{ 315, 301, 291 },
	{ 319, 346, 333 },
	{ 377, 373, 368 },
};

void drawHair() {
	glBegin(GL_TRIANGLES);

	for (size_t i = 0; i < sizeof(indices_hair) / sizeof(indices_hair[0]); i++) {
		GLuint i0 = indices_hair[i][0] - 1;
		GLuint i1 = indices_hair[i][1] - 1;
		GLuint i2 = indices_hair[i][2] - 1;

		GLfloat* v0 = vertices_hair[i0];
		GLfloat* v1 = vertices_hair[i1];
		GLfloat* v2 = vertices_hair[i2];

		GLfloat Ux = v1[0] - v0[0];
		GLfloat Uy = v1[1] - v0[1];
		GLfloat Uz = v1[2] - v0[2];

		GLfloat Vx = v2[0] - v0[0];
		GLfloat Vy = v2[1] - v0[1];
		GLfloat Vz = v2[2] - v0[2];

		GLfloat Nx = Uy * Vz - Uz * Vy;
		GLfloat Ny = Uz * Vx - Ux * Vz;
		GLfloat Nz = Ux * Vy - Uy * Vx;

		GLfloat length = sqrt(Nx * Nx + Ny * Ny + Nz * Nz);
		if (length > 0.0f) {
			Nx /= length;
			Ny /= length;
			Nz /= length;
		}

		glNormal3f(Nx, Ny, Nz);

		glVertex3f(v0[0], v0[1], v0[2]);
		glVertex3f(v1[0], v1[1], v1[2]);
		glVertex3f(v2[0], v2[1], v2[2]);
	}

	glEnd();
}

// JinGuQuan
GLfloat vertices_jinguquan[][3] = {
	{ -0.328148f, -0.086070f, 0.143374f },
	{ -0.320415f, -0.043202f, 0.145075f },
	{ -0.257062f, -0.045787f, 0.172863f },
	{ -0.399044f, -0.055729f, 0.084525f },
	{ -0.383216f, -0.083199f, 0.110054f },
	{ -0.230730f, -0.062491f, 0.168518f },
	{ -0.319676f, -0.042204f, 0.130689f },
	{ -0.392613f, -0.102257f, 0.084724f },
	{ -0.341119f, -0.091580f, 0.118594f },
	{ -0.270128f, -0.027397f, 0.150200f },
	{ -0.240113f, -0.017355f, 0.161221f },
	{ -0.277261f, -0.077031f, 0.156744f },
	{ -0.355577f, -0.049411f, 0.108357f },
	{ -0.260745f, -0.071847f, 0.152414f },
	{ -0.419108f, -0.090809f, 0.071372f },
	{ -0.224938f, -0.058405f, 0.155906f },
	{ -0.181571f, -0.038413f, 0.177162f },
	{ -0.159307f, -0.001954f, 0.165017f },
	{ -0.404182f, -0.056844f, 0.056134f },
	{ -0.433802f, -0.105549f, 0.014019f },
	{ -0.424592f, -0.059393f, 0.043747f },
	{ -0.126527f, -0.039901f, 0.152672f },
	{ -0.180524f, -0.048695f, 0.159157f },
	{ -0.155086f, -0.043615f, 0.148567f },
	{ -0.105016f, -0.032105f, 0.149578f },
	{ -0.421861f, -0.123777f, -0.021870f },
	{ -0.451227f, -0.101935f, -0.024904f },
	{ -0.463858f, -0.079961f, -0.059548f },
	{ -0.437322f, -0.061326f, -0.011148f },
	{ -0.112671f, 0.009739f, 0.141442f },
	{ -0.059609f, 0.004668f, 0.132181f },
	{ -0.073196f, -0.023328f, 0.113986f },
	{ -0.108027f, -0.029991f, 0.133637f },
	{ -0.439467f, -0.110978f, -0.047385f },
	{ -0.035063f, 0.026882f, 0.101700f },
	{ -0.450502f, -0.062708f, -0.027407f },
	{ -0.073740f, 0.017689f, 0.117355f },
	{ -0.449939f, -0.112738f, -0.076778f },
	{ -0.454615f, -0.095975f, -0.097437f },
	{ -0.133802f, 0.109238f, 0.107109f },
	{ -0.131823f, 0.107370f, 0.107568f },
	{ -0.135084f, 0.110563f, 0.105159f },
	{ -0.136141f, 0.111633f, 0.105717f },
	{ -0.137039f, 0.112449f, 0.105355f },
	{ -0.131941f, 0.107642f, 0.106462f },
	{ -0.136214f, 0.111842f, 0.104806f },
	{ -0.135524f, 0.111842f, 0.104484f },
	{ -0.134772f, 0.111892f, 0.104516f },
	{ -0.136078f, 0.112209f, 0.104311f },
	{ -0.136059f, 0.113288f, 0.103899f },
	{ -0.450483f, -0.060011f, -0.079364f },
	{ 0.003192f, -0.005165f, 0.077376f },
	{ -0.044501f, -0.016081f, 0.088747f },
	{ -0.058688f, 0.058802f, 0.111387f },
	{ -0.061064f, 0.075056f, 0.097168f },
	{ -0.057558f, 0.027848f, 0.097645f },
	{ -0.452361f, -0.070124f, -0.109532f },
	{ -0.437000f, -0.056568f, -0.109677f },
	{ -0.032451f, 0.068920f, 0.103980f },
	{ -0.038220f, 0.090122f, 0.088134f },
	{ -0.010672f, 0.036837f, 0.078074f },
	{ -0.049068f, 0.081741f, 0.066124f },
	{ -0.017162f, 0.062439f, 0.087231f },
	{ -0.026982f, 0.044279f, 0.087704f },
	{ -0.012640f, -0.003464f, 0.060401f },
	{ -0.033898f, 0.084557f, 0.056945f },
	{ 0.017007f, 0.049826f, 0.066596f },
	{ -0.001202f, 0.079559f, 0.069503f },
	{ -0.015833f, 0.078090f, 0.046187f },
	{ 0.016730f, 0.045018f, 0.044654f },
	{ 0.008794f, 0.026828f, 0.036377f },
	{ -0.005153f, 0.058194f, 0.036935f },
	{ 0.018467f, 0.082943f, 0.028268f },
	{ 0.031139f, 0.002954f, 0.015487f },
	{ -0.005075f, 0.091400f, 0.012553f },
	{ 0.033262f, 0.044747f, 0.032490f },
	{ 0.016132f, 0.005520f, 0.018730f },
	{ -0.009021f, 0.092956f, -0.006812f },
	{ 0.011936f, -0.002136f, -0.010069f },
	{ 0.028164f, 0.059676f, 0.008852f },
	{ 0.034196f, 0.035870f, 0.000172f },
	{ 0.020604f, 0.041830f, 0.004340f },
	{ 0.045357f, 0.016341f, -0.040782f },
	{ 0.006653f, 0.097600f, -0.034577f },
	{ 0.032227f, 0.055831f, -0.006327f },
	{ 0.018962f, 0.061672f, -0.016477f },
	{ 0.025483f, 0.037920f, -0.036596f },
	{ 0.037547f, -0.004707f, -0.050664f },
	{ 0.030385f, 0.068979f, -0.024954f },
	{ -0.374775f, -0.091526f, -0.249148f },
	{ -0.384540f, -0.056977f, -0.250984f },
	{ 0.026300f, 0.039086f, -0.083191f },
	{ 0.015274f, 0.041607f, -0.050452f },
	{ 0.016925f, 0.086317f, -0.046687f },
	{ 0.019981f, -0.004371f, -0.060900f },
	{ -0.370322f, -0.043842f, -0.255728f },
	{ 0.026295f, -0.008725f, -0.093899f },
	{ -0.367786f, -0.082175f, -0.267960f },
	{ -0.357823f, -0.042758f, -0.265234f },
	{ -0.352512f, -0.091817f, -0.277683f },
	{ -0.362213f, -0.035003f, -0.284732f },
	{ -0.336992f, -0.038808f, -0.281366f },
	{ -0.314692f, -0.063167f, -0.312075f },
	{ 0.019180f, 0.036442f, -0.102113f },
	{ -0.309785f, -0.093971f, -0.282378f },
	{ 0.025483f, 0.029181f, -0.144849f },
	{ 0.026227f, -0.007723f, -0.141942f },
	{ 0.017129f, -0.005737f, -0.118540f },
	{ -0.279761f, -0.071544f, -0.318846f },
	{ -0.258127f, -0.025007f, -0.315531f },
	{ -0.283833f, -0.030432f, -0.298283f },
	{ -0.001838f, -0.011188f, -0.177199f },
	{ 0.006857f, 0.032841f, -0.157584f },
	{ 0.003437f, 0.002790f, -0.207500f },
	{ -0.034342f, -0.021601f, -0.232652f },
	{ -0.233895f, -0.087512f, -0.311857f },
	{ -0.009181f, -0.017052f, -0.207337f },
	{ -0.022586f, 0.026931f, -0.203064f },
	{ -0.226548f, -0.023170f, -0.310084f },
	{ -0.219995f, -0.059983f, -0.332955f },
	{ -0.259456f, -0.048972f, -0.332094f },
	{ -0.025983f, 0.025815f, -0.220598f },
	{ -0.209908f, -0.019560f, -0.326319f },
	{ -0.049204f, -0.019755f, -0.272944f },
	{ -0.050097f, 0.014019f, -0.261098f },
	{ -0.059794f, -0.032699f, -0.268286f },
	{ -0.192533f, -0.062899f, -0.328443f },
	{ -0.063831f, 0.013530f, -0.257288f },
	{ -0.186647f, -0.014930f, -0.322801f },
	{ -0.105959f, 0.000245f, -0.287475f },
	{ -0.109609f, -0.059167f, -0.299272f },
	{ -0.088910f, -0.055412f, -0.288373f },
	{ -0.178719f, -0.043987f, -0.335980f },
	{ -0.146360f, -0.053276f, -0.308564f },
	{ -0.098017f, -0.044622f, -0.295584f },
	{ -0.122019f, -0.024268f, -0.318796f },
	{ -0.084452f, -0.024595f, -0.294917f },
	{ -0.083935f, -0.023737f, -0.294614f },
	{ -0.083894f, -0.022608f, -0.294587f },
};

GLfloat normals_jinguquan[][3] = {
	{ -0.616100f, 0.080100f, 0.783600f },
	{ -0.441700f, 0.460800f, 0.769700f },
	{ -0.325800f, 0.518000f, 0.790900f },
	{ -0.229700f, 0.971700f, 0.055600f },
	{ -0.304100f, 0.951300f, 0.050400f },
	{ -0.109900f, 0.992000f, -0.062500f },
	{ -0.292300f, 0.953600f, -0.072900f },
	{ -0.738500f, 0.178600f, 0.650100f },
	{ -0.823100f, 0.287100f, 0.489900f },
	{ -0.114900f, 0.376400f, 0.919300f },
	{ -0.112800f, 0.993400f, -0.018600f },
	{ -0.828400f, -0.453400f, 0.328800f },
	{ -0.933500f, 0.130600f, 0.333900f },
	{ -0.937500f, 0.111600f, 0.329700f },
	{ -0.946500f, -0.039100f, 0.320300f },
	{ -0.085700f, 0.996200f, -0.015200f },
	{ 0.171400f, 0.725400f, 0.666700f },
	{ 0.480300f, -0.188800f, 0.856500f },
	{ -0.816400f, 0.576800f, 0.029600f },
	{ -0.285100f, 0.947000f, -0.148200f },
	{ -0.935400f, 0.139500f, 0.324900f },
	{ 0.054700f, -0.357000f, -0.932500f },
	{ 0.063200f, -0.354100f, -0.933100f },
	{ -0.039200f, 0.900900f, 0.432200f },
	{ -0.993900f, -0.073000f, 0.082700f },
	{ -0.871500f, 0.478800f, -0.106200f },
	{ -0.648700f, 0.732900f, -0.205300f },
	{ -0.973400f, -0.021900f, -0.228200f },
	{ -0.125100f, 0.642800f, 0.755700f },
	{ -0.070800f, 0.980400f, 0.183800f },
	{ -0.596300f, 0.772000f, -0.220400f },
	{ 0.186300f, 0.966300f, -0.177800f },
	{ -0.082300f, 0.398500f, 0.913500f },
	{ -0.309100f, 0.563300f, 0.766200f },
	{ -0.105400f, -0.957100f, 0.269800f },
	{ 0.390600f, 0.919600f, -0.041300f },
	{ -0.582700f, 0.369200f, -0.724000f },
	{ 0.304300f, 0.952100f, 0.029200f },
	{ -0.596100f, 0.462000f, -0.656600f },
	{ -0.411900f, 0.544300f, -0.730800f },
	{ -0.107500f, 0.983000f, 0.149000f },
	{ -0.144500f, 0.988900f, -0.034900f },
	{ -0.081000f, 0.987300f, 0.136500f },
	{ -0.108800f, 0.956900f, -0.269300f },
	{ -0.271600f, -0.487500f, 0.829800f },
	{ -0.400200f, 0.035900f, 0.915700f },
	{ -0.177200f, -0.358300f, 0.916600f },
	{ -0.420700f, -0.643100f, 0.639900f },
	{ 0.091400f, -0.981100f, 0.170300f },
	{ -0.104700f, -0.401700f, 0.909800f },
	{ 0.135400f, -0.979800f, 0.147000f },
	{ 0.298900f, -0.954300f, -0.002600f },
	{ -0.553000f, -0.554200f, 0.622100f },
	{ 0.359700f, -0.923400f, -0.134000f },
	{ -0.026100f, -0.290100f, 0.956700f },
	{ 0.255200f, -0.743100f, 0.618700f },
	{ -0.020300f, -0.509800f, -0.860000f },
	{ 0.145200f, -0.981800f, -0.122100f },
	{ 0.336700f, 0.029500f, 0.941200f },
	{ 0.302400f, 0.129900f, 0.944300f },
	{ 0.318000f, -0.579900f, 0.750100f },
	{ -0.598200f, -0.777100f, 0.195700f },
	{ -0.179300f, -0.790400f, -0.585700f },
	{ -0.597400f, -0.801900f, 0.010000f },
	{ 0.350100f, -0.933000f, 0.082900f },
	{ -0.647400f, -0.761500f, -0.032300f },
	{ -0.866600f, -0.499000f, -0.000500f },
	{ 0.163800f, -0.981800f, -0.095600f },
	{ -0.668700f, -0.735400f, -0.109500f },
	{ 0.577700f, -0.368800f, 0.728200f },
	{ 0.296000f, -0.070100f, 0.952600f },
	{ -0.179000f, -0.404700f, 0.896800f },
	{ 0.212500f, -0.976100f, -0.045700f },
	{ -0.004300f, 0.597900f, 0.801600f },
	{ 0.546300f, 0.403500f, 0.734000f },
	{ 0.633000f, -0.324000f, 0.703100f },
	{ 0.902700f, -0.079000f, 0.423000f },
	{ 0.160300f, -0.956100f, -0.245300f },
	{ 0.586300f, 0.324700f, 0.742100f },
	{ 0.489100f, 0.603600f, 0.629600f },
	{ 0.425600f, -0.207200f, 0.880900f },
	{ -0.325200f, 0.912400f, 0.248400f },
	{ 0.655900f, -0.016800f, 0.754600f },
	{ -0.287300f, -0.951900f, 0.106000f },
	{ 0.262200f, 0.955600f, -0.134200f },
	{ 0.647000f, 0.329000f, 0.687900f },
	{ 0.452800f, -0.196300f, 0.869700f },
	{ 0.970900f, -0.236200f, 0.039500f },
	{ 0.631000f, 0.641500f, -0.436300f },
	{ 0.840400f, 0.527000f, -0.126100f },
	{ 0.463200f, -0.728300f, -0.505000f },
	{ 0.929300f, -0.341800f, -0.139800f },
	{ 0.557800f, 0.576900f, -0.596700f },
	{ 0.255000f, -0.490500f, 0.833300f },
	{ 0.567700f, 0.304500f, 0.764800f },
	{ 0.554200f, -0.337700f, 0.760800f },
	{ 0.061700f, -0.623900f, 0.779000f },
	{ 0.333500f, 0.942700f, 0.007800f },
	{ -0.155200f, 0.303400f, -0.940100f },
	{ 0.967800f, -0.135500f, 0.212300f },
	{ -0.766200f, -0.604900f, -0.216800f },
	{ 0.085400f, 0.973700f, 0.211100f },
	{ 0.922700f, 0.369500f, 0.109700f },
	{ 0.964500f, 0.260300f, -0.043600f },
	{ 0.463500f, 0.880600f, -0.099000f },
	{ 0.834500f, -0.438000f, 0.334300f },
	{ 0.214800f, -0.698400f, -0.682700f },
	{ 0.046300f, 0.724900f, 0.687300f },
	{ 0.769000f, 0.639200f, 0.004500f },
	{ 0.406300f, -0.887500f, -0.217500f },
	{ 0.969700f, -0.203700f, 0.135000f },
	{ 0.906900f, -0.399500f, 0.134100f },
	{ 0.097000f, -0.987600f, 0.123800f },
	{ 0.627000f, 0.755600f, -0.189400f },
	{ 0.761700f, 0.646400f, 0.043900f },
	{ 0.866300f, 0.049600f, -0.497000f },
	{ 0.813200f, 0.579400f, -0.054700f },
	{ 0.807400f, 0.019800f, -0.589600f },
	{ -0.853400f, -0.265100f, -0.448800f },
	{ -0.085500f, -0.989800f, 0.114200f },
	{ 0.402400f, -0.915300f, -0.019700f },
	{ -0.598100f, -0.154500f, -0.786400f },
	{ -0.094000f, -0.932200f, -0.349600f },
	{ -0.652800f, 0.073800f, -0.753900f },
	{ -0.112800f, -0.698900f, -0.706300f },
	{ -0.261500f, -0.965000f, -0.019800f },
	{ 0.947500f, -0.301100f, -0.107600f },
	{ 0.843800f, 0.528000f, -0.096000f },
	{ 0.056800f, 0.985600f, -0.159100f },
	{ 0.982400f, 0.005100f, -0.187000f },
	{ -0.293600f, -0.687300f, -0.664400f },
	{ 0.271200f, 0.954700f, -0.122200f },
	{ 0.373100f, 0.880500f, -0.292600f },
	{ -0.167200f, -0.959300f, 0.227400f },
	{ -0.252200f, -0.311000f, -0.916400f },
	{ -0.406000f, 0.534700f, -0.741100f },
	{ 0.944200f, -0.006900f, -0.329300f },
	{ 0.787700f, -0.503800f, -0.354600f },
	{ -0.078800f, -0.581000f, -0.810100f },
	{ 0.663500f, 0.576800f, -0.476500f },
	{ -0.133900f, -0.409300f, -0.902500f },
	{ -0.240600f, 0.560900f, -0.792200f },
	{ 0.755700f, -0.484200f, -0.441000f },
	{ 0.654000f, 0.526900f, -0.542900f },
	{ -0.064100f, 0.295200f, -0.953300f },
	{ -0.367700f, -0.780400f, 0.505700f },
	{ 0.649800f, -0.664500f, -0.369100f },
	{ 0.186300f, 0.719900f, -0.668600f },
	{ 0.052300f, 0.424300f, -0.904000f },
	{ -0.023000f, -0.355600f, -0.934400f },
	{ 0.710800f, 0.249500f, -0.657700f },
	{ 0.482900f, -0.166900f, -0.859600f },
	{ 0.251600f, 0.044600f, -0.966800f },
	{ 0.127200f, -0.975900f, 0.177100f },
	{ 0.589300f, -0.041800f, -0.806800f },
	{ 0.146800f, 0.730000f, -0.667500f },
	{ 0.366400f, -0.562900f, -0.740900f },
	{ 0.566400f, -0.647100f, -0.510400f },
	{ 0.398000f, -0.445400f, -0.802000f },
	{ 0.118400f, 0.436800f, -0.891800f },
	{ 0.531200f, -0.333900f, -0.778600f },
	{ 0.506900f, -0.316600f, -0.801800f },
	{ 0.536300f, -0.010500f, -0.843900f },
	{ 0.528400f, -0.233900f, -0.816100f },
	{ 0.495100f, 0.299200f, -0.815700f },
	{ -0.092700f, 0.424100f, 0.900800f },
	{ 0.650100f, 0.751000f, 0.115300f },
	{ 0.679300f, 0.732100f, 0.050900f },
	{ -0.639900f, -0.758600f, -0.122800f },
	{ -0.289400f, -0.729200f, -0.620100f },
	{ 0.619700f, 0.219100f, 0.753600f },
	{ 0.393000f, 0.698100f, 0.598500f },
	{ -0.059700f, 0.357000f, 0.932200f },
	{ -0.062800f, 0.346300f, 0.936000f },
	{ 0.119800f, 0.992400f, 0.026900f },
	{ -0.596100f, 0.359400f, -0.718000f },
	{ 0.529800f, -0.007900f, -0.848100f },
	{ 0.502700f, 0.002400f, -0.864500f },
};
GLuint indices_jinguquan[][3] = {
	{ 1, 2, 4 },
	{ 5, 1, 4 },
	{ 2, 3, 11 },
	{ 2, 7, 13 },
	{ 2, 10, 7 },
	{ 13, 4, 2 },
	{ 2, 11, 10 },
	{ 15, 5, 4 },
	{ 15, 4, 21 },
	{ 11, 17, 18 },
	{ 21, 4, 19 },
	{ 20, 15, 27 },
	{ 15, 21, 36 },
	{ 28, 15, 36 },
	{ 27, 15, 28 },
	{ 36, 21, 29 },
	{ 18, 31, 35 },
	{ 18, 35, 30 },
	{ 51, 28, 36 },
	{ 30, 35, 37 },
	{ 34, 39, 38 },
	{ 49, 50, 47 },
	{ 47, 50, 48 },
	{ 56, 37, 35 },
	{ 56, 54, 55 },
	{ 28, 51, 57 },
	{ 51, 58, 57 },
	{ 39, 28, 57 },
	{ 55, 54, 60 },
	{ 62, 55, 66 },
	{ 55, 60, 66 },
	{ 60, 68, 69 },
	{ 72, 70, 73 },
	{ 72, 73, 75 },
	{ 79, 74, 77 },
	{ 87, 82, 81 },
	{ 91, 96, 99 },
	{ 93, 87, 92 },
	{ 91, 99, 102 },
	{ 102, 110, 103 },
	{ 102, 111, 110 },
	{ 118, 113, 122 },
	{ 110, 119, 123 },
	{ 130, 128, 125 },
	{ 129, 130, 125 },
	{ 3, 2, 1 },
	{ 1, 12, 3 },
	{ 8, 1, 5 },
	{ 8, 9, 1 },
	{ 12, 6, 3 },
	{ 9, 12, 1 },
	{ 14, 6, 12 },
	{ 15, 8, 5 },
	{ 14, 16, 6 },
	{ 6, 17, 3 },
	{ 6, 22, 17 },
	{ 23, 22, 6 },
	{ 23, 24, 22 },
	{ 25, 31, 17 },
	{ 17, 31, 18 },
	{ 22, 25, 17 },
	{ 27, 26, 20 },
	{ 33, 32, 22 },
	{ 34, 26, 27 },
	{ 32, 25, 22 },
	{ 39, 34, 27 },
	{ 28, 39, 27 },
	{ 32, 53, 25 },
	{ 41, 40, 45 },
	{ 25, 52, 31 },
	{ 35, 59, 54 },
	{ 56, 35, 54 },
	{ 53, 52, 25 },
	{ 59, 60, 54 },
	{ 31, 61, 35 },
	{ 59, 64, 63 },
	{ 64, 59, 35 },
	{ 65, 52, 53 },
	{ 61, 64, 35 },
	{ 59, 68, 60 },
	{ 61, 63, 64 },
	{ 67, 61, 31 },
	{ 52, 67, 31 },
	{ 63, 67, 59 },
	{ 66, 60, 69 },
	{ 67, 68, 59 },
	{ 61, 67, 63 },
	{ 70, 67, 52 },
	{ 69, 68, 70 },
	{ 68, 67, 70 },
	{ 65, 71, 52 },
	{ 71, 70, 52 },
	{ 72, 69, 70 },
	{ 71, 74, 70 },
	{ 76, 73, 70 },
	{ 74, 76, 70 },
	{ 77, 74, 71 },
	{ 73, 78, 75 },
	{ 82, 80, 81 },
	{ 74, 83, 76 },
	{ 80, 89, 76 },
	{ 78, 73, 84 },
	{ 76, 89, 73 },
	{ 76, 81, 80 },
	{ 85, 86, 80 },
	{ 82, 85, 80 },
	{ 82, 86, 85 },
	{ 82, 89, 86 },
	{ 89, 84, 73 },
	{ 86, 89, 80 },
	{ 87, 89, 82 },
	{ 88, 83, 74 },
	{ 79, 88, 74 },
	{ 83, 81, 76 },
	{ 89, 94, 84 },
	{ 87, 94, 89 },
	{ 83, 92, 81 },
	{ 87, 93, 94 },
	{ 91, 98, 90 },
	{ 97, 88, 95 },
	{ 107, 88, 97 },
	{ 103, 100, 98 },
	{ 101, 102, 99 },
	{ 91, 103, 98 },
	{ 100, 103, 105 },
	{ 107, 97, 108 },
	{ 107, 83, 88 },
	{ 106, 92, 83 },
	{ 104, 92, 106 },
	{ 83, 107, 106 },
	{ 103, 109, 105 },
	{ 113, 104, 106 },
	{ 113, 106, 122 },
	{ 112, 117, 107 },
	{ 121, 109, 103 },
	{ 103, 110, 121 },
	{ 107, 114, 106 },
	{ 117, 114, 107 },
	{ 109, 120, 116 },
	{ 106, 114, 122 },
	{ 109, 121, 120 },
	{ 123, 121, 110 },
	{ 117, 124, 114 },
	{ 114, 125, 122 },
	{ 121, 123, 133 },
	{ 115, 126, 117 },
	{ 126, 124, 117 },
	{ 120, 121, 127 },
	{ 123, 129, 133 },
	{ 121, 133, 127 },
	{ 124, 125, 114 },
	{ 135, 132, 131 },
	{ 134, 135, 131 },
	{ 127, 135, 134 },
	{ 135, 126, 132 },
	{ 129, 125, 136 },
	{ 133, 135, 127 },
	{ 135, 124, 126 },
	{ 133, 136, 135 },
	{ 129, 136, 133 },
	{ 137, 124, 135 },
	{ 135, 136, 137 },
	{ 136, 139, 137 },
	{ 124, 139, 136 },
	{ 136, 125, 124 },
	{ 3, 17, 11 },
	{ 41, 45, 42 },
	{ 41, 42, 40 },
	{ 43, 44, 46 },
	{ 47, 46, 49 },
	{ 43, 42, 48 },
	{ 44, 43, 48 },
	{ 49, 48, 50 },
	{ 47, 48, 49 },
	{ 81, 92, 87 },
	{ 91, 102, 103 },
	{ 139, 124, 137 },
	{ 138, 137, 139 },
};

GLuint normal_indices_jinguquan[][3] = {
	{ 1, 1, 1 },
	{ 2, 2, 2 },
	{ 3, 3, 3 },
	{ 4, 4, 4 },
	{ 5, 5, 5 },
	{ 6, 6, 6 },
	{ 7, 7, 7 },
	{ 8, 8, 8 },
	{ 9, 9, 9 },
	{ 10, 10, 10 },
	{ 11, 11, 11 },
	{ 12, 12, 12 },
	{ 13, 13, 13 },
	{ 14, 14, 14 },
	{ 15, 15, 15 },
	{ 16, 16, 16 },
	{ 17, 17, 17 },
	{ 18, 18, 18 },
	{ 19, 19, 19 },
	{ 20, 20, 20 },
	{ 21, 21, 21 },
	{ 22, 22, 22 },
	{ 23, 23, 23 },
	{ 24, 24, 24 },
	{ 25, 25, 25 },
	{ 26, 26, 26 },
	{ 27, 27, 27 },
	{ 28, 28, 28 },
	{ 29, 29, 29 },
	{ 30, 30, 30 },
	{ 31, 31, 31 },
	{ 32, 32, 32 },
	{ 33, 33, 33 },
	{ 34, 34, 34 },
	{ 35, 35, 35 },
	{ 36, 36, 36 },
	{ 37, 37, 37 },
	{ 38, 38, 38 },
	{ 39, 39, 39 },
	{ 40, 40, 40 },
	{ 41, 41, 41 },
	{ 42, 42, 42 },
	{ 43, 43, 43 },
	{ 44, 44, 44 },
	{ 45, 45, 45 },
	{ 46, 46, 46 },
	{ 47, 47, 47 },
	{ 48, 48, 48 },
	{ 49, 49, 49 },
	{ 50, 50, 50 },
	{ 51, 51, 51 },
	{ 52, 52, 52 },
	{ 53, 53, 53 },
	{ 54, 54, 54 },
	{ 55, 55, 55 },
	{ 56, 56, 56 },
	{ 57, 57, 57 },
	{ 58, 58, 58 },
	{ 59, 59, 59 },
	{ 60, 60, 60 },
	{ 61, 61, 61 },
	{ 62, 62, 62 },
	{ 63, 63, 63 },
	{ 64, 64, 64 },
	{ 65, 65, 65 },
	{ 66, 66, 66 },
	{ 67, 67, 67 },
	{ 68, 68, 68 },
	{ 69, 69, 69 },
	{ 70, 70, 70 },
	{ 71, 71, 71 },
	{ 72, 72, 72 },
	{ 73, 73, 73 },
	{ 74, 74, 74 },
	{ 75, 75, 75 },
	{ 76, 76, 76 },
	{ 77, 77, 77 },
	{ 78, 78, 78 },
	{ 79, 79, 79 },
	{ 80, 80, 80 },
	{ 81, 81, 81 },
	{ 82, 82, 82 },
	{ 83, 83, 83 },
	{ 84, 84, 84 },
	{ 85, 85, 85 },
	{ 86, 86, 86 },
	{ 87, 87, 87 },
	{ 88, 88, 88 },
	{ 89, 89, 89 },
	{ 90, 90, 90 },
	{ 91, 91, 91 },
	{ 92, 92, 92 },
	{ 93, 93, 93 },
	{ 94, 94, 94 },
	{ 95, 95, 95 },
	{ 96, 96, 96 },
	{ 97, 97, 97 },
	{ 98, 98, 98 },
	{ 99, 99, 99 },
	{ 100, 100, 100 },
	{ 101, 101, 101 },
	{ 102, 102, 102 },
	{ 103, 103, 103 },
	{ 104, 104, 104 },
	{ 105, 105, 105 },
	{ 106, 106, 106 },
	{ 107, 107, 107 },
	{ 108, 108, 108 },
	{ 109, 109, 109 },
	{ 110, 110, 110 },
	{ 111, 111, 111 },
	{ 112, 112, 112 },
	{ 113, 113, 113 },
	{ 114, 114, 114 },
	{ 115, 115, 115 },
	{ 116, 116, 116 },
	{ 117, 117, 117 },
	{ 118, 118, 118 },
	{ 119, 119, 119 },
	{ 120, 120, 120 },
	{ 121, 121, 121 },
	{ 122, 122, 122 },
	{ 123, 123, 123 },
	{ 124, 124, 124 },
	{ 125, 125, 125 },
	{ 126, 126, 126 },
	{ 127, 127, 127 },
	{ 128, 128, 128 },
	{ 129, 129, 129 },
	{ 130, 130, 130 },
	{ 131, 131, 131 },
	{ 132, 132, 132 },
	{ 133, 133, 133 },
	{ 134, 134, 134 },
	{ 135, 135, 135 },
	{ 136, 136, 136 },
	{ 137, 137, 137 },
	{ 138, 138, 138 },
	{ 139, 139, 139 },
	{ 140, 140, 140 },
	{ 141, 141, 141 },
	{ 142, 142, 142 },
	{ 143, 143, 143 },
	{ 144, 144, 144 },
	{ 145, 145, 145 },
	{ 146, 146, 146 },
	{ 147, 147, 147 },
	{ 148, 148, 148 },
	{ 149, 149, 149 },
	{ 150, 150, 150 },
	{ 151, 151, 151 },
	{ 152, 152, 152 },
	{ 153, 153, 153 },
	{ 154, 154, 154 },
	{ 155, 155, 155 },
	{ 156, 156, 156 },
	{ 157, 157, 157 },
	{ 158, 158, 158 },
	{ 159, 159, 159 },
	{ 160, 160, 160 },
	{ 161, 161, 161 },
	{ 162, 162, 162 },
	{ 163, 163, 163 },
	{ 164, 164, 164 },
	{ 165, 165, 165 },
	{ 166, 166, 166 },
	{ 167, 167, 167 },
	{ 168, 168, 168 },
	{ 169, 169, 169 },
	{ 170, 170, 170 },
	{ 171, 171, 171 },
	{ 172, 172, 172 },
	{ 173, 173, 173 },
	{ 174, 174, 174 },
	{ 175, 175, 175 },
	{ 176, 176, 176 },
	{ 177, 177, 177 },
	{ 178, 178, 178 },
};

void drawJinguquan() {
	glBegin(GL_TRIANGLES);
	size_t numFaces = sizeof(indices_jinguquan) / sizeof(indices_jinguquan[0]);
	for (size_t i = 0; i < numFaces; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint vIdx = indices_jinguquan[i][j] - 1;
			GLuint nIdx = normal_indices_jinguquan[i][j] - 1;

			glNormal3f(normals_jinguquan[nIdx][0],
				normals_jinguquan[nIdx][1],
				normals_jinguquan[nIdx][2]);

			glVertex3f(vertices_jinguquan[vIdx][0],
				vertices_jinguquan[vIdx][1],
				vertices_jinguquan[vIdx][2]);
		}
	}
	glEnd();
}

// Hair
GLfloat vertices_hairDown[][3] = {
	{ -0.299403f, -0.098778f, 0.141274f },
	{ -0.365147f, -0.138303f, 0.125714f },
	{ -0.346648f, -0.194291f, 0.113310f },
	{ -0.328148f, -0.086070f, 0.143374f },
	{ -0.230730f, -0.062491f, 0.168518f },
	{ -0.290047f, -0.133636f, 0.131338f },
	{ -0.392613f, -0.102257f, 0.084724f },
	{ -0.341119f, -0.091580f, 0.118594f },
	{ -0.349119f, -0.144267f, 0.103768f },
	{ -0.271561f, -0.120343f, 0.137180f },
	{ -0.426596f, -0.096623f, 0.081386f },
	{ -0.344416f, -0.115214f, 0.112054f },
	{ -0.395048f, -0.179266f, 0.086805f },
	{ -0.277261f, -0.077031f, 0.156744f },
	{ -0.364608f, -0.172713f, 0.085468f },
	{ -0.260745f, -0.071847f, 0.152414f },
	{ -0.372530f, -0.173252f, 0.067735f },
	{ -0.216480f, -0.128212f, 0.152854f },
	{ -0.419108f, -0.090809f, 0.071372f },
	{ -0.223654f, -0.071874f, 0.163802f },
	{ -0.224938f, -0.058405f, 0.155906f },
	{ -0.334135f, -0.189811f, 0.089395f },
	{ -0.269352f, -0.176654f, 0.126426f },
	{ -0.229501f, -0.183937f, 0.136322f },
	{ -0.202779f, -0.101649f, 0.158046f },
	{ -0.404863f, -0.121015f, 0.038487f },
	{ -0.336022f, -0.230338f, 0.096361f },
	{ -0.247016f, -0.160458f, 0.133166f },
	{ -0.213836f, -0.157007f, 0.139701f },
	{ -0.286441f, -0.161474f, 0.108625f },
	{ -0.292188f, -0.227799f, 0.079458f },
	{ -0.323518f, -0.228945f, 0.077168f },
	{ -0.286396f, -0.250075f, 0.089581f },
	{ -0.433802f, -0.105549f, 0.014019f },
	{ -0.320619f, -0.248860f, 0.074733f },
	{ -0.259697f, -0.194491f, 0.104666f },
	{ -0.399107f, -0.149483f, 0.048668f },
	{ -0.256495f, -0.220201f, 0.099482f },
	{ -0.162890f, -0.086074f, 0.136853f },
	{ -0.156881f, -0.068781f, 0.154962f },
	{ -0.421952f, -0.161139f, 0.037979f },
	{ -0.182269f, -0.116815f, 0.134186f },
	{ -0.208008f, -0.219766f, 0.107981f },
	{ -0.462751f, -0.098148f, 0.019452f },
	{ -0.126527f, -0.039901f, 0.152672f },
	{ -0.357142f, -0.210900f, 0.041375f },
	{ -0.373029f, -0.235073f, 0.049698f },
	{ -0.193885f, -0.143432f, 0.120666f },
	{ -0.455481f, -0.121423f, 0.009928f },
	{ -0.299299f, -0.253192f, 0.049153f },
	{ -0.397166f, -0.177724f, 0.022087f },
	{ -0.186370f, -0.078913f, 0.147319f },
	{ -0.186709f, -0.078101f, 0.147928f },
	{ -0.186593f, -0.078387f, 0.147696f },
	{ -0.197944f, -0.229653f, 0.113501f },
	{ -0.180524f, -0.048695f, 0.159157f },
	{ -0.417285f, -0.216569f, 0.025556f },
	{ -0.337586f, -0.256353f, 0.046954f },
	{ -0.394377f, -0.203100f, 0.016309f },
	{ -0.325699f, -0.235495f, 0.050677f },
	{ -0.356901f, -0.232788f, 0.035144f },
	{ -0.155086f, -0.043615f, 0.148567f },
	{ -0.188397f, -0.176558f, 0.112081f },
	{ -0.266373f, -0.229382f, 0.085128f },
	{ -0.183825f, -0.212079f, 0.099895f },
	{ -0.242839f, -0.241717f, 0.071399f },
	{ -0.266273f, -0.228207f, 0.084447f },
	{ -0.393420f, -0.176554f, 0.005570f },
	{ -0.105016f, -0.032105f, 0.149578f },
	{ -0.349967f, -0.262017f, 0.019338f },
	{ -0.248925f, -0.219925f, 0.084588f },
	{ -0.421861f, -0.123777f, -0.021870f },
	{ -0.250917f, -0.270557f, 0.054986f },
	{ -0.451227f, -0.101935f, -0.024904f },
	{ -0.143035f, -0.093567f, 0.134884f },
	{ -0.226063f, -0.251518f, 0.087813f },
	{ -0.356526f, -0.239830f, 0.026377f },
	{ -0.215332f, -0.264748f, 0.042881f },
	{ -0.355573f, -0.240433f, 0.025978f },
	{ -0.464483f, -0.144580f, -0.012200f },
	{ -0.187753f, -0.238238f, 0.095382f },
	{ -0.355682f, -0.240529f, 0.025665f },
	{ -0.421199f, -0.144889f, -0.009392f },
	{ -0.328425f, -0.257006f, -0.001896f },
	{ -0.423090f, -0.202215f, -0.012713f },
	{ -0.203372f, -0.247105f, 0.073014f },
	{ -0.185980f, -0.255183f, 0.088429f },
	{ -0.407438f, -0.204419f, -0.026273f },
	{ -0.424954f, -0.199797f, -0.034414f },
	{ -0.305059f, -0.271405f, 0.011570f },
	{ -0.125143f, -0.062822f, 0.122127f },
	{ -0.411185f, -0.232524f, -0.017162f },
	{ -0.073196f, -0.023328f, 0.113986f },
	{ -0.380014f, -0.223749f, -0.029774f },
	{ -0.108027f, -0.029991f, 0.133637f },
	{ -0.415807f, -0.179439f, -0.048196f },
	{ -0.372349f, -0.225589f, -0.004576f },
	{ -0.441998f, -0.153257f, -0.032564f },
	{ -0.439467f, -0.110978f, -0.047385f },
	{ -0.311168f, -0.284299f, 0.011515f },
	{ -0.240988f, -0.284544f, 0.029738f },
	{ -0.323314f, -0.281664f, -0.029289f },
	{ -0.475695f, -0.104842f, -0.059013f },
	{ -0.067110f, -0.054309f, 0.090520f },
	{ -0.464687f, -0.169824f, -0.061177f },
	{ -0.449939f, -0.112738f, -0.076778f },
	{ -0.059885f, -0.046622f, 0.098026f },
	{ -0.430560f, -0.166531f, -0.065812f },
	{ -0.454615f, -0.095975f, -0.097437f },
	{ -0.240576f, -0.286172f, -0.001860f },
	{ -0.276078f, -0.277660f, -0.009524f },
	{ -0.385882f, -0.228896f, -0.069513f },
	{ -0.425249f, -0.216052f, -0.078592f },
	{ -0.427031f, -0.177380f, -0.082225f },
	{ -0.212361f, -0.281709f, 0.009293f },
	{ -0.094598f, -0.051361f, 0.103917f },
	{ -0.300346f, -0.280100f, -0.055698f },
	{ -0.264649f, -0.296336f, -0.028840f },
	{ -0.363986f, -0.237332f, -0.054075f },
	{ -0.397016f, -0.197018f, -0.098058f },
	{ -0.359156f, -0.268095f, -0.041036f },
	{ -0.472484f, -0.094842f, -0.103745f },
	{ 0.003192f, -0.005165f, 0.077376f },
	{ -0.044501f, -0.016081f, 0.088747f },
	{ -0.390513f, -0.231798f, -0.081771f },
	{ -0.416133f, -0.241304f, -0.070538f },
	{ -0.252299f, -0.288621f, -0.015139f },
	{ -0.251855f, -0.288463f, -0.014545f },
	{ -0.283358f, -0.294199f, -0.061639f },
	{ -0.251887f, -0.288675f, -0.015012f },
	{ -0.317122f, -0.281370f, -0.069589f },
	{ -0.332194f, -0.280190f, -0.083481f },
	{ -0.428283f, -0.145424f, -0.113727f },
	{ -0.037694f, -0.050164f, 0.077839f },
	{ -0.452361f, -0.070124f, -0.109532f },
	{ -0.437000f, -0.056568f, -0.109677f },
	{ -0.423925f, -0.115917f, -0.116544f },
	{ -0.456960f, -0.141025f, -0.125297f },
	{ -0.428269f, -0.184731f, -0.114349f },
	{ -0.464207f, -0.047058f, -0.141138f },
	{ -0.024827f, -0.067457f, 0.048768f },
	{ -0.296474f, -0.276789f, -0.111146f },
	{ -0.347849f, -0.248516f, -0.103804f },
	{ -0.439744f, -0.036064f, -0.130690f },
	{ -0.390727f, -0.214460f, -0.117764f },
	{ -0.416355f, -0.228665f, -0.121868f },
	{ -0.415249f, -0.206777f, -0.134495f },
	{ -0.471695f, -0.027025f, -0.150273f },
	{ -0.428378f, -0.150367f, -0.135850f },
	{ -0.012640f, -0.003464f, 0.060401f },
	{ -0.463282f, -0.094451f, -0.160405f },
	{ -0.448465f, -0.091885f, -0.146559f },
	{ -0.360254f, -0.221912f, -0.148826f },
	{ -0.433091f, -0.143868f, -0.154840f },
	{ -0.013439f, -0.055729f, 0.059952f },
	{ -0.354099f, -0.258593f, -0.143370f },
	{ -0.442569f, -0.096084f, -0.159058f },
	{ -0.348738f, -0.263622f, -0.129383f },
	{ -0.442333f, -0.085222f, -0.164137f },
	{ -0.394758f, -0.182273f, -0.145488f },
	{ 0.005356f, -0.054064f, 0.050382f },
	{ -0.001039f, -0.091526f, 0.022477f },
	{ -0.428918f, -0.051357f, -0.168836f },
	{ 0.009592f, -0.027991f, 0.051163f },
	{ -0.304446f, -0.273691f, -0.138445f },
	{ -0.389569f, -0.207907f, -0.169539f },
	{ -0.423208f, -0.100171f, -0.177811f },
	{ 0.008794f, 0.026828f, 0.036377f },
	{ -0.405107f, -0.151256f, -0.183240f },
	{ -0.428446f, -0.157552f, -0.195123f },
	{ 0.029719f, -0.030803f, 0.047344f },
	{ -0.318320f, -0.254815f, -0.150168f },
	{ -0.420206f, -0.076083f, -0.179013f },
	{ -0.366943f, -0.208773f, -0.169865f },
	{ 0.021823f, -0.055520f, 0.019452f },
	{ -0.326661f, -0.234787f, -0.151751f },
	{ -0.326461f, -0.234733f, -0.151806f },
	{ -0.326148f, -0.234706f, -0.152196f },
	{ -0.336910f, -0.225708f, -0.163452f },
	{ 0.031139f, 0.002954f, 0.015487f },
	{ -0.426546f, -0.093277f, -0.213464f },
	{ -0.418568f, -0.049620f, -0.190652f },
	{ -0.377266f, -0.208537f, -0.185218f },
	{ 0.008127f, -0.070954f, 0.009937f },
	{ -0.336271f, -0.255958f, -0.181902f },
	{ -0.292460f, -0.275995f, -0.152763f },
	{ 0.016132f, 0.005520f, 0.018730f },
	{ -0.394595f, -0.157003f, -0.196592f },
	{ -0.420882f, -0.078660f, -0.211432f },
	{ 0.004557f, -0.061579f, -0.014218f },
	{ -0.440030f, -0.077118f, -0.210851f },
	{ -0.264799f, -0.283043f, -0.152981f },
	{ -0.317540f, -0.263709f, -0.187163f },
	{ -0.352448f, -0.214519f, -0.201231f },
	{ -0.365242f, -0.181117f, -0.199594f },
	{ -0.399556f, -0.031805f, -0.216497f },
	{ -0.399230f, -0.150367f, -0.215813f },
	{ -0.326315f, -0.254393f, -0.184696f },
	{ -0.435712f, -0.088243f, -0.225505f },
	{ 0.011936f, -0.002136f, -0.010069f },
	{ -0.405057f, -0.096919f, -0.220965f },
	{ 0.026662f, -0.031184f, -0.021366f },
	{ -0.285426f, -0.280880f, -0.216429f },
	{ -0.282550f, -0.261283f, -0.182723f },
	{ -0.360467f, -0.219358f, -0.235242f },
	{ -0.274345f, -0.268090f, -0.207037f },
	{ -0.433240f, -0.017075f, -0.239419f },
	{ -0.297943f, -0.249700f, -0.197698f },
	{ -0.370875f, -0.193085f, -0.231441f },
	{ -0.343137f, -0.205603f, -0.218847f },
	{ -0.384717f, -0.137891f, -0.238094f },
	{ -0.360453f, -0.143088f, -0.244839f },
	{ 0.016449f, -0.042486f, -0.035933f },
	{ 0.037547f, -0.004707f, -0.050664f },
	{ -0.372725f, -0.104860f, -0.227450f },
	{ 0.014816f, -0.002625f, -0.041729f },
	{ -0.309712f, -0.222978f, -0.212897f },
	{ 0.008481f, -0.040767f, -0.066007f },
	{ -0.374775f, -0.091526f, -0.249148f },
	{ -0.376195f, -0.155723f, -0.256494f },
	{ -0.389769f, -0.132929f, -0.257578f },
	{ -0.377560f, -0.043434f, -0.234557f },
	{ -0.227187f, -0.278585f, -0.185408f },
	{ -0.384540f, -0.056977f, -0.250984f },
	{ -0.332375f, -0.178994f, -0.240952f },
	{ -0.211727f, -0.280127f, -0.224330f },
	{ -0.234217f, -0.266398f, -0.195436f },
	{ -0.201563f, -0.285455f, -0.177085f },
	{ -0.202493f, -0.284716f, -0.177552f },
	{ -0.200973f, -0.284589f, -0.177054f },
	{ -0.372395f, -0.045906f, -0.242095f },
	{ -0.375392f, -0.044473f, -0.237863f },
	{ -0.375324f, -0.044282f, -0.237850f },
	{ -0.201849f, -0.285937f, -0.177340f },
	{ -0.201187f, -0.285524f, -0.177571f },
	{ -0.201763f, -0.284381f, -0.177979f },
	{ -0.183667f, -0.277224f, -0.186596f },
	{ -0.375387f, -0.044132f, -0.237923f },
	{ -0.313812f, -0.213590f, -0.253152f },
	{ -0.275117f, -0.252103f, -0.237555f },
	{ 0.019981f, -0.004371f, -0.060900f },
	{ -0.231741f, -0.275710f, -0.245809f },
	{ -0.309734f, -0.234479f, -0.255605f },
	{ -0.346439f, -0.160885f, -0.293657f },
	{ -0.227282f, -0.261314f, -0.223319f },
	{ -0.370322f, -0.043842f, -0.255728f },
	{ -0.388772f, -0.084624f, -0.275887f },
	{ -0.363283f, -0.129147f, -0.271226f },
	{ 0.026295f, -0.008725f, -0.093899f },
	{ -0.247125f, -0.252793f, -0.236997f },
	{ -0.256785f, -0.243437f, -0.227749f },
	{ -0.121026f, -0.266984f, -0.164713f },
	{ -0.367786f, -0.082175f, -0.267960f },
	{ -0.357823f, -0.042758f, -0.265234f },
	{ -0.175662f, -0.265600f, -0.202991f },
	{ -0.144804f, -0.267523f, -0.180387f },
	{ -0.331921f, -0.152399f, -0.271338f },
	{ -0.108186f, -0.254779f, -0.177158f },
	{ -0.274713f, -0.215299f, -0.244308f },
	{ -0.263579f, -0.230543f, -0.269306f },
	{ 0.003437f, -0.034830f, -0.106266f },
	{ -0.134849f, -0.288921f, -0.206438f },
	{ -0.352512f, -0.091817f, -0.277683f },
	{ -0.310066f, -0.217036f, -0.272218f },
	{ -0.336992f, -0.038808f, -0.281366f },
	{ -0.186951f, -0.249600f, -0.213250f },
	{ -0.307676f, -0.156205f, -0.277479f },
	{ -0.202166f, -0.234983f, -0.240797f },
	{ -0.268962f, -0.198687f, -0.274100f },
	{ -0.302043f, -0.174041f, -0.274649f },
	{ -0.314692f, -0.063167f, -0.312075f },
	{ -0.309785f, -0.093971f, -0.282378f },
	{ -0.162274f, -0.269660f, -0.212175f },
	{ -0.298315f, -0.173402f, -0.297466f },
	{ -0.326252f, -0.179189f, -0.285960f },
	{ 0.026227f, -0.007723f, -0.141942f },
	{ -0.355900f, -0.080166f, -0.304859f },
	{ 0.017129f, -0.005737f, -0.118540f },
	{ -0.040523f, -0.225382f, -0.189236f },
	{ -0.186605f, -0.254897f, -0.252916f },
	{ -0.102240f, -0.240525f, -0.188610f },
	{ -0.183839f, -0.246326f, -0.245111f },
	{ -0.129157f, -0.248933f, -0.211187f },
	{ 0.018562f, -0.022690f, -0.142295f },
	{ -0.314932f, -0.130326f, -0.302537f },
	{ -0.232100f, -0.238642f, -0.266454f },
	{ -0.071096f, -0.219944f, -0.192238f },
	{ -0.119352f, -0.235781f, -0.212466f },
	{ -0.002001f, -0.037624f, -0.140899f },
	{ -0.285113f, -0.173892f, -0.295258f },
	{ -0.198588f, -0.230407f, -0.281592f },
	{ -0.241651f, -0.198024f, -0.281266f },
	{ -0.279761f, -0.071544f, -0.318846f },
	{ -0.225220f, -0.207086f, -0.290985f },
	{ -0.286101f, -0.162789f, -0.317549f },
	{ 0.006566f, -0.037624f, -0.180192f },
	{ -0.206411f, -0.204351f, -0.294741f },
	{ -0.270682f, -0.202809f, -0.300654f },
	{ -0.140251f, -0.230334f, -0.261683f },
	{ -0.141407f, -0.227486f, -0.245251f },
	{ -0.287893f, -0.114325f, -0.295942f },
	{ -0.045104f, -0.213399f, -0.188850f },
	{ -0.074248f, -0.221989f, -0.226892f },
	{ -0.315862f, -0.109654f, -0.331852f },
	{ -0.010767f, -0.058056f, -0.173676f },
	{ -0.085228f, -0.236034f, -0.215273f },
	{ -0.097523f, -0.210986f, -0.231532f },
	{ -0.287308f, -0.089005f, -0.334207f },
	{ -0.042156f, -0.184065f, -0.188451f },
	{ -0.024309f, -0.089708f, -0.188555f },
	{ -0.254540f, -0.143882f, -0.292767f },
	{ -0.037040f, -0.181702f, -0.205068f },
	{ -0.243610f, -0.175144f, -0.328007f },
	{ -0.040038f, -0.198823f, -0.217962f },
	{ -0.223410f, -0.153851f, -0.316352f },
	{ -0.039612f, -0.114879f, -0.197422f },
	{ -0.243546f, -0.168309f, -0.308360f },
	{ -0.001838f, -0.011188f, -0.177199f },
	{ -0.066833f, -0.203304f, -0.220938f },
	{ -0.153571f, -0.211485f, -0.271011f },
	{ -0.289539f, -0.061330f, -0.344220f },
	{ -0.168551f, -0.221395f, -0.288450f },
	{ -0.125361f, -0.218347f, -0.266023f },
	{ -0.037222f, -0.144567f, -0.220294f },
	{ -0.091514f, -0.191857f, -0.237673f },
	{ -0.109783f, -0.215912f, -0.273466f },
	{ -0.031580f, -0.118652f, -0.222751f },
	{ -0.199985f, -0.189353f, -0.321903f },
	{ -0.160346f, -0.201463f, -0.277239f },
	{ -0.054596f, -0.183756f, -0.229459f },
	{ -0.196565f, -0.148884f, -0.301054f },
	{ -0.022001f, -0.076351f, -0.215178f },
	{ -0.206856f, -0.169588f, -0.297969f },
	{ -0.034342f, -0.021601f, -0.232652f },
	{ -0.185912f, -0.184332f, -0.285461f },
	{ -0.043889f, -0.102048f, -0.236249f },
	{ -0.082851f, -0.183131f, -0.251370f },
	{ -0.137234f, -0.190882f, -0.312256f },
	{ -0.233895f, -0.087512f, -0.311857f },
	{ -0.009181f, -0.017052f, -0.207337f },
	{ -0.114181f, -0.194151f, -0.263342f },
	{ -0.017239f, -0.045711f, -0.231332f },
	{ -0.083365f, -0.160368f, -0.252177f },
	{ -0.130177f, -0.186563f, -0.273252f },
	{ -0.175693f, -0.138399f, -0.342669f },
	{ -0.032591f, -0.094352f, -0.241591f },
	{ -0.025548f, -0.082678f, -0.236195f },
	{ -0.153235f, -0.172540f, -0.305426f },
	{ -0.226049f, -0.106815f, -0.319993f },
	{ -0.142668f, -0.194183f, -0.284577f },
	{ -0.142423f, -0.193530f, -0.284681f },
	{ -0.142118f, -0.194142f, -0.284845f },
	{ -0.212924f, -0.072682f, -0.346040f },
	{ -0.266318f, -0.096533f, -0.343368f },
	{ -0.219995f, -0.059983f, -0.332955f },
	{ -0.259456f, -0.048972f, -0.332094f },
	{ -0.140685f, -0.146267f, -0.298016f },
	{ -0.063781f, -0.132712f, -0.271179f },
	{ -0.074933f, -0.078216f, -0.270195f },
	{ -0.165997f, -0.131822f, -0.317580f },
	{ -0.059345f, -0.116625f, -0.258952f },
	{ -0.041558f, -0.057757f, -0.244454f },
	{ -0.184678f, -0.094941f, -0.340262f },
	{ -0.083477f, -0.096207f, -0.279357f },
	{ -0.059794f, -0.032699f, -0.268286f },
	{ -0.141978f, -0.102461f, -0.308179f },
	{ -0.192533f, -0.062899f, -0.328443f },
	{ -0.214389f, -0.053085f, -0.350861f },
	{ -0.109609f, -0.059167f, -0.299272f },
	{ -0.088910f, -0.055412f, -0.288373f },
	{ -0.138563f, -0.080579f, -0.307335f },
	{ -0.146360f, -0.053276f, -0.308564f },
	{ -0.098017f, -0.044622f, -0.295584f },
};

GLfloat normals_hairDown[][3] = {
	{ -0.493000f, -0.167500f, 0.853700f },
	{ -0.489800f, -0.116000f, 0.864100f },
	{ -0.434100f, -0.308200f, 0.846500f },
	{ -0.199400f, -0.425100f, 0.882900f },
	{ -0.519100f, -0.159900f, 0.839600f },
	{ -0.732100f, 0.293800f, -0.614500f },
	{ -0.025600f, 0.390600f, 0.920200f },
	{ -0.258800f, 0.470000f, 0.843900f },
	{ -0.207400f, 0.976200f, 0.063000f },
	{ -0.163800f, -0.197000f, 0.966600f },
	{ -0.736300f, -0.581200f, 0.346600f },
	{ -0.834500f, 0.175100f, -0.522400f },
	{ 0.075600f, 0.188000f, 0.979300f },
	{ -0.805600f, -0.433700f, 0.403600f },
	{ -0.664000f, 0.227400f, -0.712300f },
	{ -0.421200f, -0.006100f, 0.906900f },
	{ -0.820700f, -0.416400f, 0.391300f },
	{ -0.751700f, -0.555800f, 0.355000f },
	{ -0.190800f, 0.296100f, 0.935900f },
	{ -0.039900f, 0.998100f, 0.046400f },
	{ -0.276100f, -0.297200f, 0.914000f },
	{ 0.089600f, 0.510000f, 0.855500f },
	{ 0.283600f, 0.925800f, 0.249800f },
	{ 0.114300f, -0.805100f, 0.582000f },
	{ -0.260800f, -0.221900f, 0.939500f },
	{ 0.005500f, 0.986900f, 0.161000f },
	{ -0.165600f, 0.358000f, 0.918900f },
	{ -0.864400f, 0.305200f, 0.399600f },
	{ -0.246200f, 0.501600f, 0.829300f },
	{ -0.576200f, -0.241100f, 0.780900f },
	{ -0.448800f, -0.249200f, 0.858200f },
	{ -0.739300f, -0.487600f, 0.464500f },
	{ -0.183000f, -0.032100f, 0.982600f },
	{ 0.097600f, 0.559000f, 0.823400f },
	{ -0.622300f, -0.441200f, -0.646600f },
	{ -0.777500f, -0.211600f, -0.592200f },
	{ 0.030200f, 0.931100f, -0.363400f },
	{ -0.763600f, 0.253800f, 0.593700f },
	{ -0.216900f, 0.966600f, 0.136600f },
	{ -0.249300f, 0.114000f, 0.961700f },
	{ -0.698900f, -0.460700f, 0.547100f },
	{ -0.236300f, 0.334000f, 0.912500f },
	{ -0.307200f, -0.217000f, 0.926600f },
	{ 0.446500f, 0.196800f, 0.872900f },
	{ -0.935400f, 0.139500f, 0.324900f },
	{ -0.278900f, 0.619300f, 0.734000f },
	{ -0.809800f, -0.177800f, 0.559100f },
	{ -0.882500f, -0.456700f, 0.112200f },
	{ -0.376200f, 0.923400f, -0.076500f },
	{ -0.180200f, 0.743500f, 0.644000f },
	{ -0.296200f, -0.858600f, 0.418400f },
	{ -0.492300f, -0.106800f, 0.863900f },
	{ -0.365500f, 0.060600f, 0.928900f },
	{ -0.790000f, 0.315000f, 0.526000f },
	{ -0.840400f, -0.539800f, 0.047500f },
	{ -0.439000f, 0.505400f, 0.742900f },
	{ -0.648100f, -0.661000f, 0.378200f },
	{ -0.220800f, 0.118800f, 0.968100f },
	{ 0.231600f, 0.949200f, -0.213100f },
	{ -0.946700f, -0.287800f, 0.144700f },
	{ -0.691000f, 0.169100f, 0.702800f },
	{ -0.842900f, -0.345800f, 0.412200f },
	{ 0.045600f, 0.912800f, 0.405800f },
	{ -0.864400f, -0.489900f, 0.113200f },
	{ -0.854600f, -0.518200f, 0.034800f },
	{ -0.633900f, -0.593500f, 0.495800f },
	{ -0.821400f, -0.469800f, 0.323500f },
	{ -0.484600f, 0.606000f, 0.630800f },
	{ -0.137100f, -0.134600f, -0.981400f },
	{ -0.595600f, -0.306700f, -0.742400f },
	{ -0.361500f, -0.863000f, -0.353000f },
	{ -0.792200f, -0.252300f, 0.555700f },
	{ -0.911300f, -0.346500f, 0.222200f },
	{ -0.744800f, 0.433400f, 0.507400f },
	{ -0.823200f, -0.308200f, 0.476800f },
	{ -0.992200f, 0.124200f, 0.010800f },
	{ 0.083800f, 0.836700f, 0.541200f },
	{ -0.924200f, -0.212900f, 0.317100f },
	{ -0.105400f, -0.957100f, 0.269800f },
	{ -0.873700f, 0.240200f, 0.423100f },
	{ -0.935000f, -0.245900f, 0.255400f },
	{ -0.017600f, 0.829200f, 0.558700f },
	{ -0.888700f, -0.354600f, 0.290500f },
	{ -0.982800f, -0.181400f, 0.034900f },
	{ -0.761200f, -0.388700f, -0.519200f },
	{ -0.818000f, 0.500900f, 0.283000f },
	{ -0.646300f, 0.761800f, 0.044000f },
	{ -0.946800f, -0.207900f, 0.245600f },
	{ -0.957000f, -0.216700f, 0.192900f },
	{ -0.772900f, -0.570600f, -0.277600f },
	{ -0.563900f, 0.678800f, 0.470400f },
	{ -0.845000f, -0.080500f, -0.528700f },
	{ -0.591400f, -0.775500f, -0.221000f },
	{ 0.252900f, 0.951200f, 0.176700f },
	{ -0.826600f, -0.085700f, -0.556300f },
	{ -0.339200f, -0.928400f, 0.151500f },
	{ -0.929900f, -0.354900f, 0.096100f },
	{ -0.883800f, -0.467500f, -0.019000f },
	{ -0.703800f, -0.647100f, -0.293000f },
	{ -0.981100f, 0.175300f, 0.082300f },
	{ -0.869800f, -0.489300f, 0.064000f },
	{ -0.978900f, -0.197400f, 0.053700f },
	{ -0.677000f, 0.735900f, 0.008500f },
	{ -0.240800f, 0.901800f, 0.358800f },
	{ -0.582700f, 0.369200f, -0.724000f },
	{ -0.972200f, -0.171000f, -0.160100f },
	{ -0.821300f, 0.435300f, 0.368700f },
	{ -0.833400f, -0.551500f, -0.034900f },
	{ -0.735300f, -0.672000f, -0.088300f },
	{ -0.596100f, 0.462000f, -0.656600f },
	{ -0.116400f, 0.846800f, -0.519000f },
	{ -0.515200f, -0.702400f, -0.491100f },
	{ -0.945900f, -0.323700f, -0.020800f },
	{ -0.967300f, 0.099600f, 0.233400f },
	{ -0.950800f, -0.306900f, -0.041600f },
	{ -0.666800f, -0.249200f, -0.702300f },
	{ -0.932500f, -0.340500f, -0.120000f },
	{ -0.860100f, -0.429300f, -0.275500f },
	{ -0.778600f, -0.452900f, -0.434300f },
	{ -0.933800f, -0.271700f, -0.232700f },
	{ -0.998800f, -0.046100f, 0.019300f },
	{ -0.922400f, 0.063500f, 0.381000f },
	{ -0.825200f, -0.563500f, 0.039600f },
	{ -0.540100f, -0.647600f, -0.537400f },
	{ -0.728700f, 0.657700f, 0.190800f },
	{ -0.439200f, 0.021800f, -0.898100f },
	{ -0.106900f, -0.575900f, -0.810500f },
	{ -0.863900f, 0.494600f, -0.095100f },
	{ -0.860100f, 0.044800f, -0.508200f },
	{ -0.500800f, 0.865000f, -0.033200f },
	{ -0.924200f, -0.155000f, -0.349000f },
	{ 0.037900f, 0.928400f, 0.369500f },
	{ 0.091400f, -0.981100f, 0.170300f },
	{ 0.135400f, -0.979800f, 0.147000f },
	{ 0.298900f, -0.954300f, -0.002600f },
	{ -0.815700f, -0.087900f, -0.571800f },
	{ -0.003900f, 0.217200f, 0.976100f },
	{ -0.324900f, -0.380200f, 0.866000f },
	{ 0.084400f, 0.833000f, 0.546800f },
	{ 0.359700f, -0.923400f, -0.134000f },
	{ -0.518600f, -0.155800f, 0.840700f },
	{ -0.303400f, -0.425100f, 0.852800f },
	{ -0.858100f, -0.176700f, -0.482100f },
	{ -0.273600f, -0.363900f, 0.890300f },
	{ -0.274900f, -0.238600f, 0.931400f },
	{ -0.169300f, -0.200100f, 0.965000f },
	{ -0.095500f, -0.320400f, 0.942500f },
	{ 0.354000f, 0.354700f, 0.865400f },
	{ 0.243900f, 0.032700f, 0.969300f },
	{ -0.463600f, -0.872200f, 0.155900f },
	{ -0.748200f, -0.584000f, 0.314900f },
	{ 0.223400f, -0.952700f, -0.206100f },
	{ -0.253900f, -0.816500f, 0.518400f },
	{ -0.910100f, -0.289900f, -0.296200f },
	{ 0.426600f, 0.126000f, 0.895600f },
	{ -0.654500f, -0.603500f, -0.455500f },
	{ -0.834800f, -0.054500f, -0.547800f },
	{ -0.752900f, -0.631900f, 0.183900f },
	{ -0.021300f, -0.228400f, 0.973300f },
	{ -0.057900f, -0.312000f, 0.948300f },
	{ -0.215600f, -0.932500f, 0.289600f },
	{ 0.329500f, 0.570500f, 0.752300f },
	{ -0.290400f, -0.694700f, 0.658100f },
	{ -0.020300f, -0.509800f, -0.860000f },
	{ 0.406600f, 0.412800f, 0.815000f },
	{ -0.024800f, -0.826600f, 0.562300f },
	{ -0.770600f, -0.034400f, -0.636400f },
	{ -0.413600f, -0.785500f, 0.460400f },
	{ -0.644500f, -0.721900f, -0.251800f },
	{ -0.650900f, -0.678300f, 0.341100f },
	{ -0.530700f, -0.811600f, 0.244400f },
	{ 0.069400f, -0.732900f, 0.676800f },
	{ -0.456800f, -0.808700f, 0.370700f },
	{ -0.620900f, -0.783400f, 0.027400f },
	{ 0.077400f, -0.963200f, -0.257300f },
	{ -0.601400f, -0.791000f, -0.112500f },
	{ 0.340000f, 0.208800f, 0.916900f },
	{ -0.021900f, -0.163600f, 0.986300f },
	{ 0.284500f, 0.671600f, 0.684100f },
	{ 0.145200f, -0.981800f, -0.122100f },
	{ 0.524500f, -0.215100f, 0.823800f },
	{ 0.403300f, -0.406500f, 0.819800f },
	{ -0.658500f, -0.725400f, -0.200700f },
	{ 0.533100f, -0.556400f, 0.637300f },
	{ 0.547500f, -0.408500f, 0.730300f },
	{ 0.154000f, 0.900700f, -0.406200f },
	{ -0.670300f, 0.223700f, -0.707600f },
	{ -0.221200f, -0.269300f, 0.937300f },
	{ -0.681600f, 0.084500f, -0.726900f },
	{ -0.223700f, -0.923500f, 0.311700f },
	{ 0.711200f, -0.063600f, 0.700100f },
	{ -0.530200f, -0.811900f, 0.244400f },
	{ -0.323900f, -0.939600f, -0.110800f },
	{ -0.711100f, 0.196400f, -0.675100f },
	{ -0.259300f, -0.954200f, -0.149500f },
	{ 0.417500f, -0.382300f, 0.824300f },
	{ 0.083600f, -0.510500f, 0.855800f },
	{ -0.044200f, -0.151100f, 0.987500f },
	{ -0.598200f, -0.777100f, 0.195700f },
	{ -0.326900f, -0.838600f, 0.435700f },
	{ -0.355900f, -0.914100f, 0.194500f },
	{ -0.006800f, -0.514500f, 0.857400f },
	{ 0.190300f, -0.748300f, 0.635500f },
	{ -0.057000f, 0.385200f, 0.921100f },
	{ -0.646700f, -0.705000f, -0.291300f },
	{ -0.340100f, -0.252300f, 0.905900f },
	{ -0.100100f, -0.470800f, 0.876500f },
	{ -0.049200f, -0.383600f, 0.922200f },
	{ -0.495700f, 0.278400f, -0.822600f },
	{ 0.803600f, -0.216300f, 0.554500f },
	{ -0.288600f, -0.311400f, 0.905400f },
	{ 0.589100f, -0.673000f, 0.447200f },
	{ -0.074200f, -0.887800f, -0.454300f },
	{ 0.701400f, 0.128200f, 0.701200f },
	{ -0.462500f, -0.595400f, 0.657000f },
	{ -0.643200f, -0.404400f, -0.650100f },
	{ 0.197300f, 0.275600f, 0.940800f },
	{ -0.667400f, -0.187900f, -0.720600f },
	{ 0.017600f, -0.799300f, 0.600600f },
	{ -0.052600f, -0.935400f, 0.349600f },
	{ -0.111800f, -0.926500f, -0.359400f },
	{ -0.179300f, -0.790400f, -0.585700f },
	{ -0.426000f, -0.902500f, 0.063700f },
	{ -0.153400f, -0.952200f, 0.264100f },
	{ -0.700800f, -0.320600f, -0.637200f },
	{ -0.537700f, -0.670100f, -0.511700f },
	{ -0.597400f, -0.801900f, 0.010000f },
	{ 0.278700f, -0.872900f, 0.400500f },
	{ -0.481900f, -0.716700f, -0.504100f },
	{ -0.252100f, -0.273200f, 0.928300f },
	{ -0.145500f, -0.654600f, -0.741900f },
	{ 0.553000f, -0.654200f, 0.515900f },
	{ -0.257300f, -0.849100f, -0.461400f },
	{ -0.749800f, -0.630900f, -0.199600f },
	{ -0.326800f, -0.731900f, 0.597900f },
	{ 0.350100f, -0.933000f, 0.082900f },
	{ -0.439400f, -0.720600f, 0.536400f },
	{ 0.757300f, -0.317700f, 0.570600f },
	{ -0.776400f, -0.591900f, 0.216500f },
	{ -0.647400f, -0.761500f, -0.032300f },
	{ 0.206500f, 0.969600f, -0.131600f },
	{ 0.209100f, -0.746700f, 0.631400f },
	{ -0.202100f, -0.746400f, 0.634100f },
	{ 0.002200f, 0.807500f, 0.589900f },
	{ -0.387200f, -0.881400f, -0.270600f },
	{ -0.471400f, -0.339300f, -0.814000f },
	{ 0.163800f, -0.981800f, -0.095600f },
	{ -0.532300f, 0.255600f, -0.807100f },
	{ -0.387100f, 0.051700f, -0.920600f },
	{ -0.305200f, -0.362600f, 0.880600f },
	{ -0.111000f, -0.879600f, -0.462700f },
	{ -0.358100f, -0.580900f, 0.731000f },
	{ 0.395200f, -0.805400f, 0.441700f },
	{ 0.145200f, -0.396200f, 0.906600f },
	{ -0.864400f, -0.305100f, -0.399600f },
	{ -0.477100f, -0.862700f, 0.167500f },
	{ -0.155100f, 0.808500f, -0.567700f },
	{ -0.016800f, -0.998500f, 0.051200f },
	{ -0.601900f, -0.362000f, -0.711800f },
	{ -0.539300f, -0.768100f, 0.345100f },
	{ -0.510500f, -0.114400f, -0.852300f },
	{ 0.135600f, -0.989400f, 0.052700f },
	{ -0.496200f, -0.060100f, -0.866100f },
	{ -0.361800f, -0.867200f, 0.342000f },
	{ -0.298700f, -0.411800f, -0.860900f },
	{ 0.672400f, -0.116600f, 0.731000f },
	{ -0.206000f, -0.761600f, 0.614500f },
	{ -0.242800f, -0.876900f, 0.414800f },
	{ -0.247700f, -0.402000f, 0.881500f },
	{ -0.700600f, -0.514700f, -0.494200f },
	{ -0.333600f, -0.813000f, 0.477200f },
	{ -0.358700f, -0.878900f, 0.314500f },
	{ -0.641800f, -0.551000f, -0.533400f },
	{ 0.659800f, -0.106300f, 0.743900f },
	{ 0.329200f, -0.799700f, 0.502100f },
	{ 0.212500f, -0.976100f, -0.045700f },
	{ 0.229900f, 0.834100f, -0.501400f },
	{ -0.275200f, -0.051000f, -0.960000f },
	{ -0.406400f, -0.724300f, 0.557000f },
	{ -0.428300f, 0.091900f, -0.899000f },
	{ -0.403900f, -0.288700f, -0.868100f },
	{ -0.419200f, -0.898500f, -0.129900f },
	{ -0.393900f, -0.626300f, -0.672700f },
	{ -0.523200f, -0.714100f, 0.465100f },
	{ -0.668400f, -0.564100f, -0.484800f },
	{ 0.565000f, -0.147000f, 0.811900f },
	{ -0.437900f, -0.628700f, -0.642600f },
	{ 0.356200f, -0.725300f, 0.589100f },
	{ 0.160300f, -0.956100f, -0.245300f },
	{ 0.668300f, -0.016600f, 0.743700f },
	{ -0.375600f, -0.109500f, -0.920300f },
	{ -0.660100f, -0.748800f, -0.059800f },
	{ -0.530300f, -0.720900f, 0.446200f },
	{ -0.346300f, 0.776700f, -0.526100f },
	{ 0.243100f, -0.782600f, 0.573100f },
	{ -0.941500f, -0.335100f, 0.036900f },
	{ -0.466800f, -0.873900f, -0.135300f },
	{ -0.274500f, -0.960800f, -0.038800f },
	{ -0.846700f, -0.327300f, -0.419400f },
	{ -0.358900f, -0.798200f, 0.483900f },
	{ -0.367000f, -0.107600f, -0.924000f },
	{ 0.454700f, -0.014600f, 0.890500f },
	{ -0.368500f, -0.794800f, 0.482200f },
	{ -0.912500f, -0.156800f, -0.377800f },
	{ -0.404600f, -0.200600f, -0.892200f },
	{ -0.697300f, -0.713300f, -0.071100f },
	{ 0.049400f, -0.714000f, 0.698400f },
	{ 0.398400f, 0.884800f, -0.241600f },
	{ -0.293400f, -0.176200f, -0.939600f },
	{ 0.407400f, -0.589300f, 0.697700f },
	{ 0.307600f, -0.078400f, 0.948300f },
	{ -0.229900f, -0.972300f, -0.043200f },
	{ -0.684100f, -0.479800f, -0.549300f },
	{ -0.696600f, -0.291400f, -0.655600f },
	{ -0.703800f, -0.176200f, -0.688200f },
	{ 0.572300f, 0.221300f, 0.789600f },
	{ -0.595300f, -0.693200f, -0.406300f },
	{ -0.536400f, -0.070300f, -0.841000f },
	{ 0.093300f, 0.452200f, -0.887000f },
	{ -0.231300f, 0.299500f, -0.925600f },
	{ 0.214700f, 0.257300f, 0.942200f },
	{ 0.463200f, -0.728300f, -0.505000f },
	{ 0.178200f, -0.058400f, 0.982300f },
	{ -0.566000f, 0.029400f, -0.823900f },
	{ -0.261100f, -0.935900f, -0.236400f },
	{ 0.593100f, -0.543600f, 0.593900f },
	{ -0.166300f, -0.172300f, -0.970900f },
	{ -0.093900f, -0.574200f, -0.813300f },
	{ -0.040100f, -0.853200f, -0.520100f },
	{ 0.832300f, -0.510300f, 0.216600f },
	{ 0.797500f, -0.530500f, -0.287400f },
	{ -0.251500f, -0.858900f, -0.446200f },
	{ 0.301700f, -0.936800f, 0.177100f },
	{ -0.030700f, -0.471500f, -0.881300f },
	{ -0.823000f, -0.308900f, 0.476700f },
	{ -0.284200f, -0.935300f, -0.210900f },
	{ -0.674000f, -0.590300f, 0.444100f },
	{ 0.937000f, 0.083400f, -0.339100f },
	{ 0.940900f, 0.338300f, -0.017300f },
	{ 0.061700f, -0.623900f, 0.779000f },
	{ -0.337800f, -0.931800f, -0.132800f },
	{ -0.709300f, -0.513800f, -0.482600f },
	{ -0.021100f, -0.838300f, -0.544700f },
	{ 0.774100f, -0.543100f, -0.325200f },
	{ -0.032800f, 0.908400f, -0.416800f },
	{ -0.774000f, -0.493200f, -0.397100f },
	{ 0.218900f, -0.526700f, -0.821400f },
	{ -0.673600f, -0.698500f, 0.241600f },
	{ -0.206100f, -0.381900f, -0.900900f },
	{ -0.044400f, 0.070000f, -0.996600f },
	{ -0.896500f, -0.356300f, 0.263200f },
	{ -0.219200f, -0.845200f, -0.487500f },
	{ 0.114500f, -0.906200f, -0.407100f },
	{ -0.816900f, -0.275400f, 0.506700f },
	{ -0.018400f, 0.144600f, -0.989300f },
	{ 0.981900f, 0.089600f, -0.166900f },
	{ -0.637600f, -0.762500f, -0.109500f },
	{ -0.864200f, -0.502000f, 0.035100f },
	{ 0.717100f, -0.230900f, -0.657700f },
	{ -0.283700f, 0.239000f, -0.928700f },
	{ 0.236100f, 0.947300f, 0.216300f },
	{ 0.762700f, 0.141200f, 0.631100f },
	{ -0.606000f, -0.457400f, -0.650800f },
	{ 0.720300f, -0.604100f, -0.340900f },
	{ 0.136900f, -0.710500f, -0.690200f },
	{ -0.343500f, -0.706200f, -0.619100f },
	{ 0.287300f, 0.644100f, -0.708900f },
	{ -0.726000f, -0.687500f, 0.014000f },
	{ -0.026000f, -0.829700f, -0.557500f },
	{ -0.151400f, -0.847400f, -0.508900f },
	{ -0.275400f, -0.039400f, -0.960500f },
	{ 0.794900f, -0.599700f, -0.092000f },
	{ 0.900900f, 0.427400f, 0.075400f },
	{ 0.097000f, -0.987600f, 0.123800f },
	{ -0.258400f, -0.303200f, -0.917200f },
	{ -0.088300f, -0.996100f, 0.007300f },
	{ -0.088500f, 0.388800f, -0.917100f },
	{ 0.553900f, 0.768700f, -0.319900f },
	{ -0.610800f, -0.791600f, 0.015500f },
	{ 0.359200f, -0.336900f, -0.870400f },
	{ 0.693300f, -0.685300f, -0.222900f },
	{ 0.384100f, 0.466000f, -0.797000f },
	{ 0.834300f, -0.045700f, -0.549400f },
	{ -0.062100f, -0.995300f, 0.073900f },
	{ -0.720600f, -0.454000f, -0.524100f },
	{ -0.086400f, 0.786400f, -0.611600f },
	{ -0.339800f, -0.145400f, -0.929200f },
	{ 0.134600f, -0.538600f, -0.831800f },
	{ -0.165800f, -0.589600f, -0.790500f },
	{ -0.055500f, -0.624700f, -0.778900f },
	{ 0.964500f, 0.076300f, 0.252900f },
	{ 0.442400f, -0.403700f, -0.800800f },
	{ 0.575100f, -0.149900f, -0.804200f },
	{ 0.300500f, -0.941700f, -0.151000f },
	{ 0.334500f, -0.929200f, -0.157200f },
	{ 0.197900f, -0.906500f, -0.372900f },
	{ 0.232800f, 0.436400f, -0.869100f },
	{ 0.438700f, 0.249600f, -0.863200f },
	{ -0.918800f, -0.364200f, 0.152200f },
	{ -0.353300f, 0.790000f, -0.501100f },
	{ -0.598000f, -0.774000f, -0.208100f },
	{ -0.631100f, -0.772100f, -0.074400f },
	{ 0.453700f, 0.229200f, -0.861200f },
	{ 0.930400f, -0.257300f, -0.261200f },
	{ -0.181400f, -0.982900f, -0.033100f },
	{ 0.220700f, -0.719300f, -0.658700f },
	{ 0.921200f, -0.321800f, 0.218700f },
	{ -0.540200f, -0.802900f, 0.252100f },
	{ -0.853400f, -0.265100f, -0.448800f },
	{ -0.085500f, -0.989800f, 0.114200f },
	{ -0.244100f, -0.941500f, -0.232400f },
	{ 0.574600f, -0.422100f, -0.701200f },
	{ -0.702800f, -0.711200f, -0.014600f },
	{ -0.751000f, -0.613700f, -0.243700f },
	{ 0.510000f, -0.799400f, -0.317700f },
	{ 0.283500f, -0.842200f, -0.458700f },
	{ -0.486700f, -0.653700f, -0.579400f },
	{ 0.327000f, -0.821100f, -0.467900f },
	{ -0.181100f, -0.969600f, 0.164700f },
	{ 0.335800f, -0.934000f, -0.121800f },
	{ 0.545400f, -0.247800f, -0.800700f },
	{ 0.781200f, -0.596000f, -0.185800f },
	{ 0.326500f, 0.787800f, -0.522300f },
	{ 0.620300f, -0.064800f, -0.781700f },
	{ 0.139000f, -0.656700f, -0.741300f },
	{ 0.129200f, 0.798100f, -0.588500f },
	{ -0.084100f, 0.754000f, -0.651500f },
	{ 0.079700f, 0.983600f, -0.162100f },
	{ -0.074500f, -0.128900f, -0.988900f },
	{ 0.402400f, -0.915300f, -0.019700f },
	{ 0.026700f, -0.689200f, -0.724100f },
	{ -0.598100f, -0.154500f, -0.786400f },
	{ 0.613400f, -0.071500f, -0.786500f },
	{ 0.581300f, -0.497300f, -0.644000f },
	{ -0.415900f, -0.701900f, -0.578200f },
	{ -0.652800f, 0.073800f, -0.753900f },
	{ -0.764800f, -0.629000f, -0.139300f },
	{ -0.064400f, -0.886300f, -0.458600f },
	{ 0.352100f, -0.811700f, -0.466000f },
	{ -0.934500f, -0.202000f, -0.293000f },
	{ -0.112800f, -0.698900f, -0.706300f },
	{ 0.780400f, -0.516200f, -0.352900f },
	{ -0.591900f, -0.797200f, -0.119000f },
	{ 0.455800f, -0.311300f, -0.833900f },
	{ 0.586500f, -0.535200f, -0.607900f },
	{ 0.088500f, 0.919400f, 0.383200f },
	{ 0.048100f, 0.922800f, -0.382200f },
	{ 0.487900f, -0.759000f, -0.431100f },
	{ -0.261500f, -0.965000f, -0.019800f },
	{ 0.424900f, -0.009400f, -0.905200f },
	{ 0.602300f, -0.637400f, -0.480600f },
	{ -0.544500f, -0.827300f, -0.138200f },
	{ 0.381600f, 0.032400f, -0.923800f },
	{ 0.153700f, -0.657100f, -0.738000f },
	{ 0.909200f, -0.311100f, 0.276900f },
	{ -0.361900f, -0.924600f, -0.118900f },
	{ 0.636300f, -0.529000f, -0.561600f },
	{ -0.275900f, -0.707400f, -0.650700f },
	{ -0.173700f, -0.850200f, -0.497000f },
	{ 0.460500f, -0.710300f, -0.532400f },
	{ 0.051000f, -0.247700f, -0.967500f },
	{ -0.567600f, -0.494100f, -0.658600f },
	{ -0.984300f, -0.153200f, 0.087500f },
	{ -0.544800f, -0.826700f, -0.140500f },
	{ 0.586200f, -0.809700f, -0.026700f },
	{ 0.109800f, -0.602800f, -0.790300f },
	{ 0.472200f, 0.505300f, -0.722300f },
	{ 0.555600f, -0.802000f, 0.219400f },
	{ -0.558600f, -0.806900f, -0.192000f },
	{ -0.293600f, -0.687300f, -0.664400f },
	{ 0.654500f, -0.118400f, -0.746700f },
	{ -0.136900f, -0.757100f, -0.638800f },
	{ -0.648700f, -0.692300f, -0.316100f },
	{ 0.970700f, -0.197500f, -0.136500f },
	{ 0.027400f, -0.868300f, -0.495200f },
	{ 0.636200f, -0.528900f, -0.561800f },
	{ 0.448200f, 0.776800f, -0.442300f },
	{ 0.222500f, -0.876900f, -0.426000f },
	{ 0.179000f, 0.100900f, -0.978700f },
	{ -0.494400f, -0.861700f, 0.114600f },
	{ -0.288500f, -0.957300f, 0.016500f },
	{ 0.566400f, -0.161500f, -0.808200f },
	{ -0.063100f, 0.986800f, -0.149100f },
	{ 0.024700f, -0.988300f, -0.150700f },
	{ -0.926000f, -0.341600f, -0.160900f },
	{ 0.834200f, 0.053200f, -0.548900f },
	{ -0.440600f, -0.892900f, 0.092800f },
	{ -0.137700f, -0.789600f, -0.598000f },
	{ 0.777500f, -0.605500f, 0.169500f },
	{ 0.623900f, -0.017400f, -0.781300f },
	{ 0.621700f, -0.188300f, -0.760300f },
	{ 0.194600f, -0.890200f, -0.411900f },
	{ 0.628200f, 0.665700f, -0.402700f },
	{ 0.745200f, -0.409800f, -0.526000f },
	{ 0.826500f, 0.330600f, -0.455600f },
	{ 0.987500f, -0.100900f, 0.121300f },
	{ -0.598500f, -0.729200f, -0.331900f },
	{ 0.132000f, -0.442200f, -0.887200f },
	{ 0.161300f, -0.879000f, -0.448800f },
	{ -0.565500f, -0.687200f, -0.456000f },
	{ 0.575100f, 0.103700f, -0.811500f },
	{ 0.480600f, -0.709900f, -0.514800f },
	{ -0.823600f, -0.521400f, -0.223200f },
	{ 0.939300f, 0.275400f, 0.204800f },
	{ 0.738900f, -0.080100f, -0.669000f },
	{ -0.521100f, 0.280100f, -0.806200f },
	{ 0.744700f, -0.368300f, -0.556600f },
	{ -0.565200f, -0.684000f, -0.461200f },
	{ 0.552000f, -0.786200f, -0.277700f },
	{ 0.942100f, 0.131200f, 0.308700f },
	{ -0.167200f, -0.959300f, 0.227400f },
	{ 0.039300f, -0.316600f, -0.947700f },
	{ 0.214600f, -0.974000f, -0.072400f },
	{ 0.182900f, -0.981200f, 0.061800f },
	{ 0.953400f, 0.004100f, 0.301700f },
	{ 0.571700f, 0.034300f, -0.819700f },
	{ -0.252200f, -0.311000f, -0.916400f },
	{ 0.782100f, 0.578000f, -0.232900f },
	{ 0.930700f, -0.352900f, -0.096400f },
	{ 0.800600f, -0.260300f, -0.539700f },
	{ 0.907200f, -0.356700f, -0.223300f },
	{ -0.018600f, -0.761600f, -0.647800f },
	{ 0.327200f, -0.296400f, -0.897300f },
	{ -0.018700f, -0.837900f, -0.545600f },
	{ 0.125100f, 0.936900f, -0.326400f },
	{ 0.601900f, 0.199000f, -0.773300f },
	{ 0.739600f, 0.659100f, 0.136300f },
	{ 0.183600f, -0.658900f, -0.729400f },
	{ 0.864900f, -0.493500f, -0.091900f },
	{ 0.512900f, -0.623300f, -0.590300f },
	{ 0.196100f, -0.766600f, -0.611400f },
	{ 0.046800f, -0.699000f, -0.713500f },
	{ 0.966800f, -0.222400f, -0.126100f },
	{ 0.660400f, 0.422300f, -0.620900f },
	{ -0.138100f, -0.588400f, -0.796700f },
	{ 0.422100f, -0.845900f, -0.326000f },
	{ 0.950600f, -0.302500f, -0.069400f },
	{ 0.290500f, 0.469500f, -0.833800f },
	{ 0.814300f, 0.579500f, 0.032700f },
	{ 0.959800f, -0.232200f, -0.157500f },
	{ 0.560400f, -0.201400f, -0.803400f },
	{ -0.078800f, -0.581000f, -0.810100f },
	{ 0.619600f, -0.000200f, -0.784900f },
	{ 0.904500f, 0.319500f, -0.282500f },
	{ 0.871100f, -0.482200f, -0.093800f },
	{ 0.689100f, 0.632700f, -0.353300f },
	{ 0.611900f, -0.014200f, -0.790800f },
	{ -0.281600f, -0.723000f, -0.630800f },
	{ 0.799800f, -0.224400f, -0.556800f },
	{ 0.510700f, -0.369500f, -0.776300f },
	{ 0.746800f, 0.039500f, -0.663900f },
	{ -0.488100f, -0.643400f, -0.589700f },
	{ 0.471400f, 0.733700f, -0.489300f },
	{ -0.011000f, -0.696500f, -0.717500f },
	{ 0.638700f, -0.348800f, -0.685800f },
	{ 0.500200f, -0.038900f, -0.865100f },
	{ 0.831600f, 0.546100f, -0.100600f },
	{ 0.732700f, -0.248700f, -0.633500f },
	{ -0.234700f, -0.531000f, -0.814200f },
	{ -0.752700f, -0.441200f, -0.488700f },
	{ 0.701600f, -0.309700f, -0.641700f },
	{ 0.426400f, -0.725300f, -0.540400f },
	{ 0.494100f, -0.039500f, -0.868500f },
	{ 0.114300f, -0.616300f, -0.779200f },
	{ 0.832100f, -0.253500f, -0.493400f },
	{ 0.891400f, 0.091600f, -0.443900f },
	{ -0.133900f, -0.409300f, -0.902500f },
	{ 0.758400f, -0.186100f, -0.624600f },
	{ 0.847300f, 0.451900f, -0.279000f },
	{ -0.098400f, -0.866500f, -0.489500f },
	{ 0.767200f, -0.224000f, -0.601000f },
	{ 0.736700f, -0.003600f, -0.676200f },
	{ 0.512600f, 0.838300f, -0.185600f },
	{ -0.827200f, -0.103400f, -0.552300f },
	{ 0.586100f, -0.447300f, -0.675600f },
	{ 0.789000f, 0.145500f, -0.597000f },
	{ -0.125500f, -0.565100f, -0.815500f },
	{ 0.090400f, -0.706400f, -0.702000f },
	{ 0.757300f, -0.185100f, -0.626300f },
	{ -0.253600f, -0.531500f, -0.808200f },
	{ 0.743000f, 0.263000f, -0.615500f },
	{ 0.672200f, 0.056700f, -0.738200f },
	{ 0.662300f, 0.436500f, -0.609000f },
	{ 0.537400f, -0.175500f, -0.824900f },
	{ 0.176200f, -0.722600f, -0.668400f },
	{ 0.566400f, -0.312900f, -0.762400f },
	{ 0.852800f, 0.508900f, -0.117400f },
	{ 0.564400f, -0.205800f, -0.799400f },
	{ -0.367700f, -0.780400f, 0.505700f },
	{ 0.672400f, 0.609800f, -0.419700f },
	{ 0.186300f, 0.719900f, -0.668600f },
	{ 0.358500f, -0.019900f, -0.933300f },
	{ 0.398000f, -0.410200f, -0.820600f },
	{ 0.610700f, -0.086900f, -0.787000f },
	{ 0.382600f, 0.067800f, -0.921400f },
	{ 0.660300f, 0.662600f, -0.353600f },
	{ 0.630100f, -0.021300f, -0.776300f },
	{ 0.249200f, 0.027600f, -0.968100f },
	{ 0.609700f, 0.241700f, -0.754900f },
	{ 0.482900f, -0.166900f, -0.859600f },
	{ 0.251600f, 0.044600f, -0.966800f },
	{ 0.127200f, -0.975900f, 0.177100f },
	{ 0.589300f, -0.041800f, -0.806800f },
	{ 0.011000f, -0.238100f, -0.971200f },
	{ 0.296600f, 0.458000f, 0.838000f },
	{ 0.204500f, -0.531300f, 0.822200f },
	{ 0.267900f, -0.504000f, 0.821100f },
	{ -0.859900f, -0.482700f, 0.166200f },
	{ 0.399600f, -0.028800f, 0.916200f },
	{ -0.226300f, 0.782800f, 0.579700f },
	{ 0.170800f, -0.982900f, 0.068600f },
	{ -0.177800f, 0.368400f, 0.912500f },
	{ -0.155500f, 0.505200f, 0.848900f },
	{ -0.172200f, 0.345000f, 0.922700f },
	{ -0.972900f, -0.055800f, -0.224600f },
	{ -0.673400f, 0.360400f, 0.645500f },
	{ 0.511800f, -0.267000f, 0.816600f },
	{ -0.480600f, -0.745300f, -0.462100f },
	{ -0.233200f, 0.680600f, 0.694600f },
	{ -0.733400f, -0.677300f, -0.057900f },
	{ 0.573900f, -0.622200f, 0.532400f },
	{ -0.242600f, -0.432200f, -0.868500f },
	{ -0.289400f, -0.447800f, -0.846000f },
	{ -0.172200f, -0.256000f, -0.951200f },
	{ -0.421300f, -0.906900f, 0.008800f },
	{ -0.846500f, -0.502900f, -0.174900f },
	{ -0.596100f, 0.359400f, -0.718000f },
	{ -0.949700f, 0.267500f, 0.162500f },
	{ -0.528100f, 0.686000f, 0.500500f },
	{ 0.355000f, -0.933600f, -0.047800f },
	{ -0.488700f, 0.872400f, -0.008200f },
	{ -0.400300f, 0.916300f, 0.012700f },
	{ 0.382000f, 0.003900f, 0.924100f },
	{ -0.474900f, -0.333000f, -0.814600f },
	{ -0.295500f, -0.751000f, 0.590600f },
	{ -0.121300f, -0.776400f, 0.618400f },
	{ 0.371200f, 0.843600f, -0.388000f },
	{ 0.207000f, -0.776200f, 0.595600f },
	{ -0.748300f, 0.011800f, 0.663200f },
	{ -0.780800f, 0.404500f, 0.476200f },
	{ -0.287700f, -0.850100f, 0.441200f },
	{ 0.101300f, -0.684600f, -0.721900f },
	{ -0.137400f, -0.180600f, -0.973900f },
	{ 0.827500f, -0.432200f, 0.358400f },
	{ -0.181700f, -0.980500f, 0.074400f },
	{ 0.856200f, 0.349900f, -0.380100f },
};

GLuint indices_hairDown[][3] = {
	{ 12, 1, 8 },
	{ 8, 1, 14 },
	{ 11, 15, 9 },
	{ 1, 10, 14 },
	{ 7, 12, 8 },
	{ 9, 2, 12 },
	{ 11, 9, 7 },
	{ 16, 20, 21 },
	{ 17, 13, 15 },
	{ 6, 28, 10 },
	{ 15, 11, 17 },
	{ 11, 19, 26 },
	{ 6, 24, 28 },
	{ 30, 23, 6 },
	{ 46, 13, 17 },
	{ 44, 41, 37 },
	{ 49, 41, 44 },
	{ 37, 46, 17 },
	{ 26, 44, 37 },
	{ 27, 31, 32 },
	{ 41, 46, 37 },
	{ 21, 20, 40 },
	{ 44, 26, 34 },
	{ 20, 53, 40 },
	{ 38, 55, 36 },
	{ 47, 60, 61 },
	{ 64, 33, 71 },
	{ 38, 67, 64 },
	{ 64, 71, 67 },
	{ 46, 51, 59 },
	{ 61, 60, 46 },
	{ 66, 76, 71 },
	{ 71, 76, 81 },
	{ 43, 55, 65 },
	{ 88, 85, 80 },
	{ 97, 59, 68 },
	{ 80, 83, 98 },
	{ 99, 98, 83 },
	{ 92, 97, 94 },
	{ 100, 101, 90 },
	{ 87, 86, 78 },
	{ 98, 99, 103 },
	{ 90, 101, 78 },
	{ 91, 104, 116 },
	{ 99, 109, 106 },
	{ 126, 119, 112 },
	{ 108, 106, 122 },
	{ 114, 108, 122 },
	{ 125, 126, 112 },
	{ 122, 106, 109 },
	{ 128, 110, 111 },
	{ 120, 138, 139 },
	{ 138, 120, 133 },
	{ 109, 135, 140 },
	{ 139, 138, 147 },
	{ 135, 136, 148 },
	{ 143, 120, 145 },
	{ 146, 143, 145 },
	{ 138, 133, 149 },
	{ 140, 135, 148 },
	{ 133, 137, 151 },
	{ 137, 140, 152 },
	{ 151, 137, 157 },
	{ 133, 151, 149 },
	{ 149, 151, 154 },
	{ 166, 153, 160 },
	{ 166, 160, 170 },
	{ 160, 169, 170 },
	{ 153, 176, 172 },
	{ 172, 176, 178 },
	{ 176, 153, 179 },
	{ 172, 178, 179 },
	{ 169, 167, 191 },
	{ 153, 174, 183 },
	{ 185, 172, 179 },
	{ 167, 173, 189 },
	{ 191, 167, 189 },
	{ 194, 185, 179 },
	{ 200, 180, 187 },
	{ 173, 182, 207 },
	{ 185, 194, 205 },
	{ 182, 196, 207 },
	{ 195, 209, 194 },
	{ 189, 173, 207 },
	{ 201, 189, 207 },
	{ 203, 192, 206 },
	{ 205, 194, 210 },
	{ 209, 195, 211 },
	{ 209, 211, 221 },
	{ 215, 207, 219 },
	{ 247, 215, 219 },
	{ 232, 222, 238 },
	{ 222, 196, 238 },
	{ 211, 212, 221 },
	{ 232, 238, 231 },
	{ 231, 238, 196 },
	{ 208, 217, 243 },
	{ 239, 217, 225 },
	{ 223, 227, 245 },
	{ 242, 223, 245 },
	{ 239, 225, 244 },
	{ 243, 217, 239 },
	{ 224, 231, 246 },
	{ 219, 253, 247 },
	{ 224, 246, 254 },
	{ 264, 243, 239 },
	{ 244, 225, 257 },
	{ 260, 251, 259 },
	{ 251, 260, 250 },
	{ 224, 254, 265 },
	{ 242, 245, 266 },
	{ 259, 270, 269 },
	{ 257, 263, 277 },
	{ 280, 255, 282 },
	{ 270, 267, 285 },
	{ 272, 293, 301 },
	{ 291, 268, 297 },
	{ 270, 285, 304 },
	{ 291, 297, 328 },
	{ 292, 311, 317 },
	{ 313, 292, 317 },
	{ 308, 293, 321 },
	{ 299, 300, 320 },
	{ 299, 320, 338 },
	{ 297, 335, 328 },
	{ 350, 351, 352 },
	{ 329, 352, 320 },
	{ 320, 352, 338 },
	{ 339, 355, 353 },
	{ 331, 360, 345 },
	{ 355, 368, 353 },
	{ 368, 355, 367 },
	{ 7, 8, 4 },
	{ 8, 14, 4 },
	{ 16, 5, 14 },
	{ 2, 9, 22 },
	{ 22, 15, 13 },
	{ 22, 9, 15 },
	{ 7, 19, 11 },
	{ 16, 21, 5 },
	{ 7, 9, 12 },
	{ 10, 18, 14 },
	{ 2, 22, 3 },
	{ 16, 25, 20 },
	{ 23, 24, 6 },
	{ 28, 29, 10 },
	{ 13, 32, 22 },
	{ 18, 42, 14 },
	{ 42, 16, 14 },
	{ 42, 25, 16 },
	{ 11, 37, 17 },
	{ 21, 56, 5 },
	{ 35, 33, 27 },
	{ 26, 37, 11 },
	{ 39, 20, 25 },
	{ 22, 31, 3 },
	{ 32, 35, 27 },
	{ 30, 36, 23 },
	{ 40, 56, 21 },
	{ 31, 22, 32 },
	{ 10, 48, 18 },
	{ 29, 48, 10 },
	{ 23, 43, 24 },
	{ 56, 45, 5 },
	{ 63, 28, 24 },
	{ 28, 63, 29 },
	{ 32, 50, 35 },
	{ 36, 43, 23 },
	{ 49, 51, 41 },
	{ 34, 26, 19 },
	{ 32, 13, 60 },
	{ 39, 40, 53 },
	{ 70, 58, 47 },
	{ 46, 60, 13 },
	{ 35, 66, 33 },
	{ 41, 51, 46 },
	{ 40, 62, 56 },
	{ 58, 60, 47 },
	{ 43, 36, 55 },
	{ 56, 62, 45 },
	{ 65, 63, 24 },
	{ 43, 65, 24 },
	{ 49, 68, 51 },
	{ 48, 42, 18 },
	{ 42, 39, 25 },
	{ 72, 44, 34 },
	{ 47, 61, 70 },
	{ 57, 61, 46 },
	{ 44, 72, 49 },
	{ 38, 81, 55 },
	{ 63, 48, 29 },
	{ 60, 50, 32 },
	{ 50, 73, 35 },
	{ 61, 84, 70 },
	{ 71, 81, 38 },
	{ 66, 71, 33 },
	{ 73, 66, 35 },
	{ 58, 50, 60 },
	{ 74, 72, 34 },
	{ 57, 82, 77 },
	{ 84, 82, 57 },
	{ 78, 50, 58 },
	{ 84, 61, 82 },
	{ 68, 83, 80 },
	{ 49, 83, 68 },
	{ 85, 68, 80 },
	{ 73, 86, 66 },
	{ 87, 81, 76 },
	{ 57, 59, 97 },
	{ 81, 65, 55 },
	{ 85, 97, 68 },
	{ 39, 91, 40 },
	{ 76, 66, 87 },
	{ 91, 62, 40 },
	{ 89, 88, 80 },
	{ 49, 72, 83 },
	{ 91, 39, 75 },
	{ 80, 96, 89 },
	{ 91, 45, 62 },
	{ 90, 78, 58 },
	{ 86, 87, 66 },
	{ 95, 93, 45 },
	{ 94, 97, 85 },
	{ 70, 90, 58 },
	{ 80, 98, 96 },
	{ 88, 94, 85 },
	{ 99, 72, 74 },
	{ 73, 78, 86 },
	{ 97, 84, 57 },
	{ 84, 97, 92 },
	{ 50, 78, 73 },
	{ 91, 116, 45 },
	{ 84, 90, 70 },
	{ 98, 103, 96 },
	{ 92, 102, 84 },
	{ 93, 69, 45 },
	{ 89, 94, 88 },
	{ 45, 116, 95 },
	{ 96, 103, 108 },
	{ 109, 99, 74 },
	{ 106, 103, 99 },
	{ 116, 107, 95 },
	{ 102, 111, 84 },
	{ 96, 108, 105 },
	{ 84, 111, 90 },
	{ 96, 119, 89 },
	{ 93, 124, 69 },
	{ 90, 111, 100 },
	{ 92, 94, 121 },
	{ 105, 119, 96 },
	{ 111, 110, 100 },
	{ 113, 112, 105 },
	{ 101, 115, 78 },
	{ 121, 117, 92 },
	{ 121, 94, 119 },
	{ 89, 119, 94 },
	{ 105, 108, 114 },
	{ 100, 110, 101 },
	{ 106, 108, 103 },
	{ 112, 119, 105 },
	{ 105, 120, 113 },
	{ 110, 115, 101 },
	{ 105, 114, 120 },
	{ 125, 112, 113 },
	{ 119, 117, 121 },
	{ 124, 93, 107 },
	{ 118, 127, 111 },
	{ 127, 130, 128 },
	{ 126, 117, 119 },
	{ 122, 133, 114 },
	{ 126, 131, 117 },
	{ 132, 131, 126 },
	{ 114, 133, 120 },
	{ 134, 124, 107 },
	{ 104, 134, 107 },
	{ 124, 123, 69 },
	{ 109, 137, 122 },
	{ 122, 137, 133 },
	{ 131, 129, 117 },
	{ 125, 143, 126 },
	{ 113, 120, 143 },
	{ 113, 143, 125 },
	{ 126, 143, 132 },
	{ 139, 145, 120 },
	{ 140, 137, 109 },
	{ 134, 155, 124 },
	{ 132, 143, 142 },
	{ 104, 141, 134 },
	{ 150, 123, 124 },
	{ 155, 150, 124 },
	{ 149, 147, 138 },
	{ 152, 157, 137 },
	{ 147, 145, 139 },
	{ 146, 145, 153 },
	{ 141, 155, 134 },
	{ 148, 152, 140 },
	{ 146, 156, 158 },
	{ 147, 153, 145 },
	{ 148, 159, 152 },
	{ 146, 158, 143 },
	{ 160, 147, 149 },
	{ 155, 161, 150 },
	{ 158, 142, 143 },
	{ 152, 159, 157 },
	{ 146, 153, 156 },
	{ 154, 160, 149 },
	{ 162, 155, 141 },
	{ 148, 144, 163 },
	{ 147, 160, 153 },
	{ 162, 161, 155 },
	{ 161, 164, 150 },
	{ 158, 165, 142 },
	{ 151, 169, 154 },
	{ 159, 167, 157 },
	{ 167, 169, 157 },
	{ 168, 150, 164 },
	{ 154, 169, 160 },
	{ 148, 173, 159 },
	{ 157, 169, 151 },
	{ 148, 163, 173 },
	{ 164, 171, 168 },
	{ 150, 168, 123 },
	{ 161, 171, 164 },
	{ 159, 173, 167 },
	{ 156, 165, 158 },
	{ 162, 171, 161 },
	{ 156, 153, 172 },
	{ 156, 172, 165 },
	{ 166, 174, 153 },
	{ 162, 175, 171 },
	{ 184, 175, 162 },
	{ 179, 178, 176 },
	{ 176, 178, 177 },
	{ 170, 174, 166 },
	{ 185, 165, 172 },
	{ 183, 179, 153 },
	{ 170, 183, 174 },
	{ 175, 187, 171 },
	{ 187, 168, 171 },
	{ 187, 180, 168 },
	{ 185, 186, 165 },
	{ 169, 191, 181 },
	{ 198, 186, 185 },
	{ 190, 184, 162 },
	{ 169, 188, 170 },
	{ 188, 169, 181 },
	{ 183, 195, 179 },
	{ 193, 186, 198 },
	{ 170, 195, 183 },
	{ 188, 195, 170 },
	{ 194, 179, 195 },
	{ 204, 192, 186 },
	{ 193, 204, 186 },
	{ 199, 188, 181 },
	{ 191, 189, 181 },
	{ 175, 200, 187 },
	{ 197, 195, 188 },
	{ 199, 197, 188 },
	{ 184, 200, 175 },
	{ 189, 201, 181 },
	{ 199, 181, 201 },
	{ 202, 200, 184 },
	{ 199, 211, 197 },
	{ 190, 202, 184 },
	{ 193, 208, 204 },
	{ 211, 195, 197 },
	{ 199, 201, 212 },
	{ 198, 205, 193 },
	{ 205, 198, 185 },
	{ 209, 210, 194 },
	{ 199, 212, 211 },
	{ 190, 213, 202 },
	{ 200, 202, 216 },
	{ 200, 214, 180 },
	{ 207, 215, 201 },
	{ 216, 214, 200 },
	{ 212, 201, 215 },
	{ 207, 196, 224 },
	{ 208, 206, 204 },
	{ 205, 217, 208 },
	{ 218, 213, 190 },
	{ 210, 217, 205 },
	{ 216, 202, 213 },
	{ 241, 214, 216 },
	{ 221, 220, 209 },
	{ 224, 196, 222 },
	{ 207, 224, 219 },
	{ 209, 220, 210 },
	{ 210, 225, 217 },
	{ 220, 225, 210 },
	{ 241, 216, 213 },
	{ 227, 223, 203 },
	{ 238, 233, 232 },
	{ 237, 236, 226 },
	{ 226, 236, 229 },
	{ 229, 236, 230 },
	{ 206, 227, 203 },
	{ 220, 212, 225 },
	{ 215, 247, 212 },
	{ 222, 231, 224 },
	{ 246, 231, 196 },
	{ 243, 206, 208 },
	{ 221, 212, 220 },
	{ 218, 241, 213 },
	{ 223, 242, 226 },
	{ 243, 227, 206 },
	{ 218, 249, 241 },
	{ 243, 240, 227 },
	{ 224, 253, 219 },
	{ 249, 214, 241 },
	{ 250, 245, 227 },
	{ 240, 251, 227 },
	{ 251, 250, 227 },
	{ 248, 225, 212 },
	{ 226, 255, 237 },
	{ 255, 256, 237 },
	{ 248, 257, 225 },
	{ 256, 258, 252 },
	{ 255, 273, 256 },
	{ 273, 258, 256 },
	{ 264, 251, 240 },
	{ 218, 261, 249 },
	{ 256, 252, 262 },
	{ 251, 264, 259 },
	{ 275, 259, 239 },
	{ 253, 263, 247 },
	{ 256, 262, 237 },
	{ 259, 264, 239 },
	{ 263, 257, 247 },
	{ 276, 214, 249 },
	{ 243, 264, 240 },
	{ 271, 263, 253 },
	{ 242, 266, 255 },
	{ 226, 242, 255 },
	{ 275, 239, 244 },
	{ 224, 271, 253 },
	{ 282, 255, 266 },
	{ 286, 245, 250 },
	{ 286, 266, 245 },
	{ 260, 259, 269 },
	{ 263, 271, 272 },
	{ 261, 278, 249 },
	{ 274, 269, 270 },
	{ 259, 275, 270 },
	{ 286, 268, 266 },
	{ 272, 277, 263 },
	{ 267, 244, 257 },
	{ 283, 258, 273 },
	{ 276, 249, 278 },
	{ 275, 267, 270 },
	{ 283, 281, 258 },
	{ 282, 266, 268 },
	{ 244, 267, 275 },
	{ 281, 279, 258 },
	{ 261, 284, 278 },
	{ 280, 273, 255 },
	{ 283, 288, 281 },
	{ 285, 267, 257 },
	{ 260, 286, 250 },
	{ 280, 283, 273 },
	{ 287, 279, 281 },
	{ 277, 285, 257 },
	{ 298, 260, 269 },
	{ 291, 282, 268 },
	{ 289, 284, 261 },
	{ 274, 290, 269 },
	{ 280, 282, 283 },
	{ 306, 287, 281 },
	{ 292, 294, 268 },
	{ 271, 293, 272 },
	{ 286, 292, 268 },
	{ 298, 286, 260 },
	{ 295, 269, 290 },
	{ 305, 289, 261 },
	{ 294, 297, 268 },
	{ 283, 300, 288 },
	{ 277, 272, 301 },
	{ 322, 283, 282 },
	{ 277, 301, 285 },
	{ 299, 288, 300 },
	{ 299, 281, 288 },
	{ 298, 292, 286 },
	{ 298, 269, 292 },
	{ 299, 306, 281 },
	{ 304, 274, 270 },
	{ 306, 307, 287 },
	{ 303, 287, 307 },
	{ 295, 292, 269 },
	{ 305, 296, 289 },
	{ 311, 292, 295 },
	{ 299, 307, 306 },
	{ 319, 314, 302 },
	{ 301, 311, 304 },
	{ 322, 300, 283 },
	{ 302, 279, 319 },
	{ 314, 309, 302 },
	{ 313, 294, 292 },
	{ 304, 290, 274 },
	{ 291, 322, 282 },
	{ 301, 315, 311 },
	{ 304, 311, 295 },
	{ 318, 284, 289 },
	{ 304, 295, 290 },
	{ 296, 318, 289 },
	{ 303, 319, 279 },
	{ 311, 315, 317 },
	{ 318, 276, 284 },
	{ 308, 315, 301 },
	{ 323, 307, 299 },
	{ 312, 324, 309 },
	{ 318, 340, 276 },
	{ 325, 303, 307 },
	{ 312, 309, 330 },
	{ 323, 326, 307 },
	{ 327, 316, 309 },
	{ 325, 319, 303 },
	{ 356, 293, 271 },
	{ 314, 330, 309 },
	{ 310, 332, 305 },
	{ 322, 320, 300 },
	{ 307, 326, 325 },
	{ 294, 313, 297 },
	{ 333, 331, 335 },
	{ 325, 337, 319 },
	{ 313, 317, 333 },
	{ 313, 333, 335 },
	{ 327, 336, 316 },
	{ 317, 315, 333 },
	{ 346, 310, 316 },
	{ 296, 305, 334 },
	{ 337, 314, 319 },
	{ 328, 322, 291 },
	{ 324, 327, 309 },
	{ 326, 341, 325 },
	{ 329, 320, 335 },
	{ 336, 346, 316 },
	{ 347, 332, 310 },
	{ 349, 293, 339 },
	{ 342, 334, 305 },
	{ 332, 342, 305 },
	{ 297, 313, 335 },
	{ 293, 355, 339 },
	{ 330, 314, 343 },
	{ 340, 318, 296 },
	{ 310, 346, 347 },
	{ 335, 320, 328 },
	{ 337, 343, 314 },
	{ 335, 345, 329 },
	{ 330, 324, 312 },
	{ 333, 315, 331 },
	{ 322, 328, 320 },
	{ 354, 315, 308 },
	{ 293, 349, 354 },
	{ 348, 350, 329 },
	{ 348, 351, 350 },
	{ 331, 315, 349 },
	{ 354, 321, 293 },
	{ 351, 348, 344 },
	{ 349, 353, 331 },
	{ 331, 345, 335 },
	{ 340, 296, 334 },
	{ 338, 323, 299 },
	{ 354, 349, 315 },
	{ 358, 330, 343 },
	{ 358, 324, 330 },
	{ 358, 361, 324 },
	{ 293, 356, 355 },
	{ 348, 357, 344 },
	{ 347, 362, 332 },
	{ 338, 326, 323 },
	{ 324, 361, 327 },
	{ 327, 359, 336 },
	{ 341, 338, 344 },
	{ 353, 349, 339 },
	{ 342, 332, 362 },
	{ 361, 359, 327 },
	{ 363, 360, 331 },
	{ 345, 348, 329 },
	{ 345, 357, 348 },
	{ 353, 363, 331 },
	{ 358, 364, 361 },
	{ 364, 359, 361 },
	{ 365, 334, 342 },
	{ 366, 357, 360 },
	{ 359, 346, 336 },
	{ 365, 342, 362 },
	{ 347, 365, 362 },
	{ 363, 366, 360 },
	{ 334, 365, 340 },
	{ 357, 345, 360 },
	{ 355, 356, 367 },
	{ 366, 367, 371 },
	{ 370, 346, 359 },
	{ 370, 365, 347 },
	{ 371, 367, 372 },
	{ 368, 367, 366 },
	{ 347, 346, 370 },
	{ 371, 372, 369 },
	{ 368, 366, 363 },
	{ 373, 370, 369 },
	{ 372, 373, 369 },
	{ 367, 373, 372 },
	{ 373, 365, 370 },
	{ 353, 368, 363 },
	{ 31, 27, 33 },
	{ 39, 53, 52 },
	{ 53, 20, 52 },
	{ 54, 52, 53 },
	{ 52, 20, 39 },
	{ 57, 46, 59 },
	{ 71, 38, 31 },
	{ 31, 33, 64 },
	{ 31, 64, 67 },
	{ 71, 31, 67 },
	{ 68, 59, 51 },
	{ 72, 99, 83 },
	{ 95, 107, 93 },
	{ 102, 92, 117 },
	{ 136, 144, 148 },
	{ 204, 206, 192 },
	{ 235, 228, 234 },
	{ 236, 237, 235 },
	{ 229, 236, 235 },
	{ 229, 235, 234 },
	{ 222, 232, 231 },
	{ 248, 212, 247 },
	{ 224, 265, 271 },
	{ 308, 301, 293 },
	{ 304, 285, 301 },
	{ 338, 352, 329 },
	{ 351, 344, 338 },
	{ 351, 338, 329 },
	{ 350, 351, 329 },
	{ 308, 321, 354 },
	{ 61, 57, 77 },
	{ 82, 61, 77 },
	{ 79, 82, 77 },
	{ 116, 104, 107 },
	{ 118, 110, 128 },
	{ 127, 118, 128 },
	{ 111, 127, 128 },
	{ 205, 208, 193 },
	{ 257, 248, 247 },
	{ 276, 278, 284 },
	{ 303, 279, 287 },
	{ 338, 341, 326 },
};

GLuint normal_indices_hairDown[][3] = {
	{ 1, 1, 1 },
	{ 2, 2, 2 },
	{ 3, 3, 3 },
	{ 4, 4, 4 },
	{ 5, 5, 5 },
	{ 6, 6, 6 },
	{ 7, 7, 7 },
	{ 8, 8, 8 },
	{ 9, 9, 9 },
	{ 10, 10, 10 },
	{ 11, 11, 11 },
	{ 12, 12, 12 },
	{ 13, 13, 13 },
	{ 14, 14, 14 },
	{ 15, 15, 15 },
	{ 16, 16, 16 },
	{ 17, 17, 17 },
	{ 18, 18, 18 },
	{ 19, 19, 19 },
	{ 20, 20, 20 },
	{ 21, 21, 21 },
	{ 22, 22, 22 },
	{ 23, 23, 23 },
	{ 24, 24, 24 },
	{ 25, 25, 25 },
	{ 26, 26, 26 },
	{ 27, 27, 27 },
	{ 28, 28, 28 },
	{ 29, 29, 29 },
	{ 30, 30, 30 },
	{ 31, 31, 31 },
	{ 32, 32, 32 },
	{ 33, 33, 33 },
	{ 34, 34, 34 },
	{ 35, 35, 35 },
	{ 36, 36, 36 },
	{ 37, 37, 37 },
	{ 38, 38, 38 },
	{ 39, 39, 39 },
	{ 40, 40, 40 },
	{ 41, 41, 41 },
	{ 42, 42, 42 },
	{ 43, 43, 43 },
	{ 44, 44, 44 },
	{ 45, 45, 45 },
	{ 46, 46, 46 },
	{ 47, 47, 47 },
	{ 48, 48, 48 },
	{ 49, 49, 49 },
	{ 50, 50, 50 },
	{ 51, 51, 51 },
	{ 52, 52, 52 },
	{ 53, 53, 53 },
	{ 54, 54, 54 },
	{ 55, 55, 55 },
	{ 56, 56, 56 },
	{ 57, 57, 57 },
	{ 58, 58, 58 },
	{ 59, 59, 59 },
	{ 60, 60, 60 },
	{ 61, 61, 61 },
	{ 62, 62, 62 },
	{ 63, 63, 63 },
	{ 64, 64, 64 },
	{ 65, 65, 65 },
	{ 66, 66, 66 },
	{ 67, 67, 67 },
	{ 68, 68, 68 },
	{ 69, 69, 69 },
	{ 70, 70, 70 },
	{ 71, 71, 71 },
	{ 72, 72, 72 },
	{ 73, 73, 73 },
	{ 74, 74, 74 },
	{ 75, 75, 75 },
	{ 76, 76, 76 },
	{ 77, 77, 77 },
	{ 78, 78, 78 },
	{ 79, 79, 79 },
	{ 80, 80, 80 },
	{ 81, 81, 81 },
	{ 82, 82, 82 },
	{ 83, 83, 83 },
	{ 84, 84, 84 },
	{ 85, 85, 85 },
	{ 86, 86, 86 },
	{ 87, 87, 87 },
	{ 88, 88, 88 },
	{ 89, 89, 89 },
	{ 90, 90, 90 },
	{ 91, 91, 91 },
	{ 92, 92, 92 },
	{ 93, 93, 93 },
	{ 94, 94, 94 },
	{ 95, 95, 95 },
	{ 96, 96, 96 },
	{ 97, 97, 97 },
	{ 98, 98, 98 },
	{ 99, 99, 99 },
	{ 100, 100, 100 },
	{ 101, 101, 101 },
	{ 102, 102, 102 },
	{ 103, 103, 103 },
	{ 104, 104, 104 },
	{ 105, 105, 105 },
	{ 106, 106, 106 },
	{ 107, 107, 107 },
	{ 108, 108, 108 },
	{ 109, 109, 109 },
	{ 110, 110, 110 },
	{ 111, 111, 111 },
	{ 112, 112, 112 },
	{ 113, 113, 113 },
	{ 114, 114, 114 },
	{ 115, 115, 115 },
	{ 116, 116, 116 },
	{ 117, 117, 117 },
	{ 118, 118, 118 },
	{ 119, 119, 119 },
	{ 120, 120, 120 },
	{ 121, 121, 121 },
	{ 122, 122, 122 },
	{ 123, 123, 123 },
	{ 124, 124, 124 },
	{ 125, 125, 125 },
	{ 126, 126, 126 },
	{ 127, 127, 127 },
	{ 128, 128, 128 },
	{ 129, 129, 129 },
	{ 130, 130, 130 },
	{ 131, 131, 131 },
	{ 132, 132, 132 },
	{ 133, 133, 133 },
	{ 134, 134, 134 },
	{ 135, 135, 135 },
	{ 136, 136, 136 },
	{ 137, 137, 137 },
	{ 138, 138, 138 },
	{ 139, 139, 139 },
	{ 140, 140, 140 },
	{ 141, 141, 141 },
	{ 142, 142, 142 },
	{ 143, 143, 143 },
	{ 144, 144, 144 },
	{ 145, 145, 145 },
	{ 146, 146, 146 },
	{ 147, 147, 147 },
	{ 148, 148, 148 },
	{ 149, 149, 149 },
	{ 150, 150, 150 },
	{ 151, 151, 151 },
	{ 152, 152, 152 },
	{ 153, 153, 153 },
	{ 154, 154, 154 },
	{ 155, 155, 155 },
	{ 156, 156, 156 },
	{ 157, 157, 157 },
	{ 158, 158, 158 },
	{ 159, 159, 159 },
	{ 160, 160, 160 },
	{ 161, 161, 161 },
	{ 162, 162, 162 },
	{ 163, 163, 163 },
	{ 164, 164, 164 },
	{ 165, 165, 165 },
	{ 166, 166, 166 },
	{ 167, 167, 167 },
	{ 168, 168, 168 },
	{ 169, 169, 169 },
	{ 170, 170, 170 },
	{ 171, 171, 171 },
	{ 172, 172, 172 },
	{ 173, 173, 173 },
	{ 174, 174, 174 },
	{ 175, 175, 175 },
	{ 176, 176, 176 },
	{ 177, 177, 177 },
	{ 178, 178, 178 },
	{ 179, 179, 179 },
	{ 180, 180, 180 },
	{ 181, 181, 181 },
	{ 182, 182, 182 },
	{ 183, 183, 183 },
	{ 184, 184, 184 },
	{ 185, 185, 185 },
	{ 186, 186, 186 },
	{ 187, 187, 187 },
	{ 188, 188, 188 },
	{ 189, 189, 189 },
	{ 190, 190, 190 },
	{ 191, 191, 191 },
	{ 192, 192, 192 },
	{ 193, 193, 193 },
	{ 194, 194, 194 },
	{ 195, 195, 195 },
	{ 196, 196, 196 },
	{ 197, 197, 197 },
	{ 198, 198, 198 },
	{ 199, 199, 199 },
	{ 200, 200, 200 },
	{ 201, 201, 201 },
	{ 202, 202, 202 },
	{ 203, 203, 203 },
	{ 204, 204, 204 },
	{ 205, 205, 205 },
	{ 206, 206, 206 },
	{ 207, 207, 207 },
	{ 208, 208, 208 },
	{ 209, 209, 209 },
	{ 210, 210, 210 },
	{ 211, 211, 211 },
	{ 212, 212, 212 },
	{ 213, 213, 213 },
	{ 214, 214, 214 },
	{ 215, 215, 215 },
	{ 216, 216, 216 },
	{ 217, 217, 217 },
	{ 218, 218, 218 },
	{ 219, 219, 219 },
	{ 220, 220, 220 },
	{ 221, 221, 221 },
	{ 222, 222, 222 },
	{ 223, 223, 223 },
	{ 224, 224, 224 },
	{ 225, 225, 225 },
	{ 226, 226, 226 },
	{ 227, 227, 227 },
	{ 228, 228, 228 },
	{ 229, 229, 229 },
	{ 230, 230, 230 },
	{ 231, 231, 231 },
	{ 232, 232, 232 },
	{ 233, 233, 233 },
	{ 234, 234, 234 },
	{ 235, 235, 235 },
	{ 236, 236, 236 },
	{ 237, 237, 237 },
	{ 238, 238, 238 },
	{ 239, 239, 239 },
	{ 240, 240, 240 },
	{ 241, 241, 241 },
	{ 242, 242, 242 },
	{ 243, 243, 243 },
	{ 244, 244, 244 },
	{ 245, 245, 245 },
	{ 246, 246, 246 },
	{ 247, 247, 247 },
	{ 248, 248, 248 },
	{ 249, 249, 249 },
	{ 250, 250, 250 },
	{ 251, 251, 251 },
	{ 252, 252, 252 },
	{ 253, 253, 253 },
	{ 254, 254, 254 },
	{ 255, 255, 255 },
	{ 256, 256, 256 },
	{ 257, 257, 257 },
	{ 258, 258, 258 },
	{ 259, 259, 259 },
	{ 260, 260, 260 },
	{ 261, 261, 261 },
	{ 262, 262, 262 },
	{ 263, 263, 263 },
	{ 264, 264, 264 },
	{ 265, 265, 265 },
	{ 266, 266, 266 },
	{ 267, 267, 267 },
	{ 268, 268, 268 },
	{ 269, 269, 269 },
	{ 270, 270, 270 },
	{ 271, 271, 271 },
	{ 272, 272, 272 },
	{ 273, 273, 273 },
	{ 274, 274, 274 },
	{ 275, 275, 275 },
	{ 276, 276, 276 },
	{ 277, 277, 277 },
	{ 278, 278, 278 },
	{ 279, 279, 279 },
	{ 280, 280, 280 },
	{ 281, 281, 281 },
	{ 282, 282, 282 },
	{ 283, 283, 283 },
	{ 284, 284, 284 },
	{ 285, 285, 285 },
	{ 286, 286, 286 },
	{ 287, 287, 287 },
	{ 288, 288, 288 },
	{ 289, 289, 289 },
	{ 290, 290, 290 },
	{ 291, 291, 291 },
	{ 292, 292, 292 },
	{ 293, 293, 293 },
	{ 294, 294, 294 },
	{ 295, 295, 295 },
	{ 296, 296, 296 },
	{ 297, 297, 297 },
	{ 298, 298, 298 },
	{ 299, 299, 299 },
	{ 300, 300, 300 },
	{ 301, 301, 301 },
	{ 302, 302, 302 },
	{ 303, 303, 303 },
	{ 304, 304, 304 },
	{ 305, 305, 305 },
	{ 306, 306, 306 },
	{ 307, 307, 307 },
	{ 308, 308, 308 },
	{ 309, 309, 309 },
	{ 310, 310, 310 },
	{ 311, 311, 311 },
	{ 312, 312, 312 },
	{ 313, 313, 313 },
	{ 314, 314, 314 },
	{ 315, 315, 315 },
	{ 316, 316, 316 },
	{ 317, 317, 317 },
	{ 318, 318, 318 },
	{ 319, 319, 319 },
	{ 320, 320, 320 },
	{ 321, 321, 321 },
	{ 322, 322, 322 },
	{ 323, 323, 323 },
	{ 324, 324, 324 },
	{ 325, 325, 325 },
	{ 326, 326, 326 },
	{ 327, 327, 327 },
	{ 328, 328, 328 },
	{ 329, 329, 329 },
	{ 330, 330, 330 },
	{ 331, 331, 331 },
	{ 332, 332, 332 },
	{ 333, 333, 333 },
	{ 334, 334, 334 },
	{ 335, 335, 335 },
	{ 336, 336, 336 },
	{ 337, 337, 337 },
	{ 338, 338, 338 },
	{ 339, 339, 339 },
	{ 340, 340, 340 },
	{ 341, 341, 341 },
	{ 342, 342, 342 },
	{ 343, 343, 343 },
	{ 344, 344, 344 },
	{ 345, 345, 345 },
	{ 346, 346, 346 },
	{ 347, 347, 347 },
	{ 348, 348, 348 },
	{ 349, 349, 349 },
	{ 350, 350, 350 },
	{ 351, 351, 351 },
	{ 352, 352, 352 },
	{ 353, 353, 353 },
	{ 354, 354, 354 },
	{ 355, 355, 355 },
	{ 356, 356, 356 },
	{ 357, 357, 357 },
	{ 358, 358, 358 },
	{ 359, 359, 359 },
	{ 360, 360, 360 },
	{ 361, 361, 361 },
	{ 362, 362, 362 },
	{ 363, 363, 363 },
	{ 364, 364, 364 },
	{ 365, 365, 365 },
	{ 366, 366, 366 },
	{ 367, 367, 367 },
	{ 368, 368, 368 },
	{ 369, 369, 369 },
	{ 370, 370, 370 },
	{ 371, 371, 371 },
	{ 372, 372, 372 },
	{ 373, 373, 373 },
	{ 374, 374, 374 },
	{ 375, 375, 375 },
	{ 376, 376, 376 },
	{ 377, 377, 377 },
	{ 378, 378, 378 },
	{ 379, 379, 379 },
	{ 380, 380, 380 },
	{ 381, 381, 381 },
	{ 382, 382, 382 },
	{ 383, 383, 383 },
	{ 384, 384, 384 },
	{ 385, 385, 385 },
	{ 386, 386, 386 },
	{ 387, 387, 387 },
	{ 388, 388, 388 },
	{ 389, 389, 389 },
	{ 390, 390, 390 },
	{ 391, 391, 391 },
	{ 392, 392, 392 },
	{ 393, 393, 393 },
	{ 394, 394, 394 },
	{ 395, 395, 395 },
	{ 396, 396, 396 },
	{ 397, 397, 397 },
	{ 398, 398, 398 },
	{ 399, 399, 399 },
	{ 400, 400, 400 },
	{ 401, 401, 401 },
	{ 402, 402, 402 },
	{ 403, 403, 403 },
	{ 404, 404, 404 },
	{ 405, 405, 405 },
	{ 406, 406, 406 },
	{ 407, 407, 407 },
	{ 408, 408, 408 },
	{ 409, 409, 409 },
	{ 410, 410, 410 },
	{ 411, 411, 411 },
	{ 412, 412, 412 },
	{ 413, 413, 413 },
	{ 414, 414, 414 },
	{ 415, 415, 415 },
	{ 416, 416, 416 },
	{ 417, 417, 417 },
	{ 418, 418, 418 },
	{ 419, 419, 419 },
	{ 420, 420, 420 },
	{ 421, 421, 421 },
	{ 422, 422, 422 },
	{ 423, 423, 423 },
	{ 424, 424, 424 },
	{ 425, 425, 425 },
	{ 426, 426, 426 },
	{ 427, 427, 427 },
	{ 428, 428, 428 },
	{ 429, 429, 429 },
	{ 430, 430, 430 },
	{ 431, 431, 431 },
	{ 432, 432, 432 },
	{ 433, 433, 433 },
	{ 434, 434, 434 },
	{ 435, 435, 435 },
	{ 436, 436, 436 },
	{ 437, 437, 437 },
	{ 438, 438, 438 },
	{ 439, 439, 439 },
	{ 440, 440, 440 },
	{ 441, 441, 441 },
	{ 442, 442, 442 },
	{ 443, 443, 443 },
	{ 444, 444, 444 },
	{ 445, 445, 445 },
	{ 446, 446, 446 },
	{ 447, 447, 447 },
	{ 448, 448, 448 },
	{ 449, 449, 449 },
	{ 450, 450, 450 },
	{ 451, 451, 451 },
	{ 452, 452, 452 },
	{ 453, 453, 453 },
	{ 454, 454, 454 },
	{ 455, 455, 455 },
	{ 456, 456, 456 },
	{ 457, 457, 457 },
	{ 458, 458, 458 },
	{ 459, 459, 459 },
	{ 460, 460, 460 },
	{ 461, 461, 461 },
	{ 462, 462, 462 },
	{ 463, 463, 463 },
	{ 464, 464, 464 },
	{ 465, 465, 465 },
	{ 466, 466, 466 },
	{ 467, 467, 467 },
	{ 468, 468, 468 },
	{ 469, 469, 469 },
	{ 470, 470, 470 },
	{ 471, 471, 471 },
	{ 472, 472, 472 },
	{ 473, 473, 473 },
	{ 474, 474, 474 },
	{ 475, 475, 475 },
	{ 476, 476, 476 },
	{ 477, 477, 477 },
	{ 478, 478, 478 },
	{ 479, 479, 479 },
	{ 480, 480, 480 },
	{ 481, 481, 481 },
	{ 482, 482, 482 },
	{ 483, 483, 483 },
	{ 484, 484, 484 },
	{ 485, 485, 485 },
	{ 486, 486, 486 },
	{ 487, 487, 487 },
	{ 488, 488, 488 },
	{ 489, 489, 489 },
	{ 490, 490, 490 },
	{ 491, 491, 491 },
	{ 492, 492, 492 },
	{ 493, 493, 493 },
	{ 494, 494, 494 },
	{ 495, 495, 495 },
	{ 496, 496, 496 },
	{ 497, 497, 497 },
	{ 498, 498, 498 },
	{ 499, 499, 499 },
	{ 500, 500, 500 },
	{ 501, 501, 501 },
	{ 502, 502, 502 },
	{ 503, 503, 503 },
	{ 504, 504, 504 },
	{ 505, 505, 505 },
	{ 506, 506, 506 },
	{ 507, 507, 507 },
	{ 508, 508, 508 },
	{ 509, 509, 509 },
	{ 510, 510, 510 },
	{ 511, 511, 511 },
	{ 512, 512, 512 },
	{ 513, 513, 513 },
	{ 514, 514, 514 },
	{ 515, 515, 515 },
	{ 516, 516, 516 },
	{ 517, 517, 517 },
	{ 518, 518, 518 },
	{ 519, 519, 519 },
	{ 520, 520, 520 },
	{ 521, 521, 521 },
	{ 522, 522, 522 },
	{ 523, 523, 523 },
	{ 524, 524, 524 },
	{ 525, 525, 525 },
	{ 526, 526, 526 },
	{ 527, 527, 527 },
	{ 528, 528, 528 },
	{ 529, 529, 529 },
	{ 530, 530, 530 },
	{ 531, 531, 531 },
	{ 532, 532, 532 },
	{ 533, 533, 533 },
	{ 534, 534, 534 },
	{ 535, 535, 535 },
	{ 536, 536, 536 },
	{ 537, 537, 537 },
	{ 538, 538, 538 },
	{ 539, 539, 539 },
	{ 540, 540, 540 },
	{ 541, 541, 541 },
	{ 542, 542, 542 },
	{ 543, 543, 543 },
	{ 544, 544, 544 },
	{ 545, 545, 545 },
	{ 546, 546, 546 },
	{ 547, 547, 547 },
	{ 548, 548, 548 },
	{ 549, 549, 549 },
	{ 550, 550, 550 },
	{ 551, 551, 551 },
	{ 552, 552, 552 },
	{ 553, 553, 553 },
	{ 554, 554, 554 },
	{ 555, 555, 555 },
	{ 556, 556, 556 },
	{ 557, 557, 557 },
	{ 558, 558, 558 },
	{ 559, 559, 559 },
	{ 560, 560, 560 },
	{ 561, 561, 561 },
	{ 562, 562, 562 },
	{ 563, 563, 563 },
	{ 564, 564, 564 },
	{ 565, 565, 565 },
	{ 566, 566, 566 },
	{ 567, 567, 567 },
	{ 568, 568, 568 },
	{ 569, 569, 569 },
	{ 570, 570, 570 },
	{ 571, 571, 571 },
	{ 572, 572, 572 },
	{ 573, 573, 573 },
	{ 574, 574, 574 },
	{ 575, 575, 575 },
	{ 576, 576, 576 },
	{ 577, 577, 577 },
	{ 578, 578, 578 },
	{ 579, 579, 579 },
	{ 580, 580, 580 },
	{ 581, 581, 581 },
	{ 582, 582, 582 },
	{ 583, 583, 583 },
	{ 584, 584, 584 },
	{ 585, 585, 585 },
	{ 586, 586, 586 },
	{ 587, 587, 587 },
	{ 588, 588, 588 },
	{ 589, 589, 589 },
	{ 590, 590, 590 },
	{ 591, 591, 591 },
	{ 592, 592, 592 },
	{ 593, 593, 593 },
	{ 594, 594, 594 },
	{ 595, 595, 595 },
	{ 596, 596, 596 },
	{ 597, 597, 597 },
	{ 598, 598, 598 },
	{ 599, 599, 599 },
	{ 600, 600, 600 },
	{ 601, 601, 601 },
	{ 602, 602, 602 },
	{ 603, 603, 603 },
	{ 604, 604, 604 },
	{ 605, 605, 605 },
	{ 606, 606, 606 },
	{ 607, 607, 607 },
	{ 608, 608, 608 },
	{ 609, 609, 609 },
	{ 610, 610, 610 },
	{ 611, 611, 611 },
	{ 612, 612, 612 },
	{ 613, 613, 613 },
	{ 614, 614, 614 },
	{ 615, 615, 615 },
	{ 616, 616, 616 },
	{ 617, 617, 617 },
	{ 618, 618, 618 },
	{ 619, 619, 619 },
	{ 620, 620, 620 },
	{ 621, 621, 621 },
	{ 622, 622, 622 },
	{ 623, 623, 623 },
	{ 624, 624, 624 },
	{ 625, 625, 625 },
	{ 626, 626, 626 },
	{ 627, 627, 627 },
	{ 628, 628, 628 },
	{ 629, 629, 629 },
	{ 630, 630, 630 },
	{ 631, 631, 631 },
	{ 632, 632, 632 },
	{ 633, 633, 633 },
	{ 634, 634, 634 },
	{ 635, 635, 635 },
	{ 636, 636, 636 },
	{ 637, 637, 637 },
	{ 638, 638, 638 },
	{ 639, 639, 639 },
	{ 640, 640, 640 },
	{ 641, 641, 641 },
	{ 642, 642, 642 },
	{ 643, 643, 643 },
	{ 644, 644, 644 },
	{ 645, 645, 645 },
	{ 646, 646, 646 },
};

void drawHairDown() {
	glBegin(GL_TRIANGLES);
	size_t numFaces = sizeof(indices_hairDown) / sizeof(indices_hairDown[0]);
	for (size_t i = 0; i < numFaces; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint vIdx = indices_hairDown[i][j] - 1;
			GLuint nIdx = normal_indices_hairDown[i][j] - 1;

			glNormal3f(normals_hairDown[nIdx][0],
				normals_hairDown[nIdx][1],
				normals_hairDown[nIdx][2]);

			glVertex3f(vertices_hairDown[vIdx][0],
				vertices_hairDown[vIdx][1],
				vertices_hairDown[vIdx][2]);
		}
	}
	glEnd();
}

// face
GLfloat vertices_face[][3] = {
	{ -0.162890f, -0.086074f, 0.136853f },
	{ -0.182269f, -0.116815f, 0.134186f },
	{ -0.193885f, -0.143432f, 0.120666f },
	{ -0.188397f, -0.176558f, 0.112081f },
	{ -0.183825f, -0.212079f, 0.099895f },
	{ -0.143035f, -0.093567f, 0.134884f },
	{ -0.187753f, -0.238238f, 0.095382f },
	{ -0.185980f, -0.255183f, 0.088429f },
	{ -0.150808f, -0.199843f, 0.107129f },
	{ -0.131624f, -0.245300f, 0.107446f },
	{ -0.125143f, -0.062822f, 0.122127f },
	{ -0.100703f, -0.141092f, 0.105133f },
	{ -0.144722f, -0.288318f, 0.072111f },
	{ -0.095265f, -0.197249f, 0.093014f },
	{ -0.067110f, -0.054309f, 0.090520f },
	{ -0.092340f, -0.126638f, 0.099990f },
	{ -0.178016f, -0.295085f, 0.027189f },
	{ -0.102366f, -0.158335f, 0.099124f },
	{ -0.070057f, -0.253142f, 0.088075f },
	{ -0.086616f, -0.095948f, 0.108979f },
	{ -0.062361f, -0.087562f, 0.101128f },
	{ -0.086321f, -0.190445f, 0.084134f },
	{ -0.094598f, -0.051361f, 0.103917f },
	{ -0.077382f, -0.218927f, 0.102257f },
	{ -0.104004f, -0.303910f, 0.034872f },
	{ -0.076411f, -0.113953f, 0.086588f },
	{ -0.079880f, -0.094474f, 0.103559f },
	{ -0.080928f, -0.093372f, 0.102965f },
	{ -0.074742f, -0.128199f, 0.079364f },
	{ -0.064293f, -0.095109f, 0.089672f },
	{ -0.085967f, -0.172908f, 0.088964f },
	{ -0.085106f, -0.172006f, 0.088719f },
	{ -0.083287f, -0.172109f, 0.087694f },
	{ -0.083073f, -0.170141f, 0.088007f },
	{ -0.063645f, -0.161914f, 0.073118f },
	{ -0.049762f, -0.110084f, 0.086706f },
	{ -0.082765f, -0.171271f, 0.087599f },
	{ -0.053032f, -0.119949f, 0.068701f },
	{ -0.020442f, -0.294327f, 0.002190f },
	{ -0.151692f, -0.302568f, 0.019148f },
	{ -0.055000f, -0.141283f, 0.049879f },
	{ -0.043258f, -0.106624f, 0.069961f },
	{ -0.060370f, -0.183457f, 0.040478f },
	{ -0.017284f, -0.213653f, 0.042696f },
	{ -0.028455f, -0.243971f, 0.043802f },
	{ -0.024827f, -0.067457f, 0.048768f },
	{ -0.052755f, -0.190201f, 0.044895f },
	{ -0.028555f, -0.121899f, 0.054714f },
	{ -0.111102f, -0.308477f, -0.006776f },
	{ -0.051041f, -0.167089f, 0.034414f },
	{ -0.017842f, -0.098959f, 0.050559f },
	{ -0.015588f, -0.246783f, 0.026490f },
	{ 0.019692f, -0.244611f, 0.020704f },
	{ -0.077292f, -0.310264f, -0.045185f },
	{ 0.005288f, -0.274844f, 0.006789f },
	{ -0.010700f, -0.165842f, 0.012953f },
	{ -0.001039f, -0.091526f, 0.022477f },
	{ 0.014439f, -0.195575f, 0.035883f },
	{ 0.012766f, -0.212039f, 0.026486f },
	{ 0.009093f, -0.246108f, 0.007030f },
	{ 0.000611f, -0.189039f, 0.017211f },
	{ 0.020276f, -0.189874f, 0.001841f },
	{ -0.029879f, -0.297397f, -0.054646f },
	{ -0.006912f, -0.161088f, -0.012304f },
	{ 0.010639f, -0.236792f, -0.033293f },
	{ 0.010095f, -0.103390f, -0.007783f },
	{ 0.014762f, -0.206351f, 0.001819f },
	{ 0.004557f, -0.061579f, -0.014218f },
	{ 0.005695f, -0.243771f, -0.011932f },
	{ 0.006812f, -0.244652f, -0.011742f },
	{ 0.005972f, -0.243835f, -0.014132f },
	{ 0.004103f, -0.242167f, -0.017724f },
	{ 0.008372f, -0.256925f, -0.043707f },
	{ -0.076149f, -0.299751f, -0.091613f },
	{ -0.014596f, -0.172350f, -0.039797f },
	{ 0.010349f, -0.117028f, -0.025656f },
	{ 0.019251f, -0.194486f, -0.093477f },
	{ -0.010549f, -0.137133f, -0.045367f },
	{ 0.013075f, -0.082138f, -0.059417f },
	{ -0.002123f, -0.181415f, -0.059780f },
	{ -0.010581f, -0.180123f, -0.060451f },
	{ 0.021646f, -0.077648f, -0.063199f },
	{ 0.023855f, -0.215907f, -0.115582f },
	{ -0.007225f, -0.182223f, -0.052954f },
	{ -0.007579f, -0.181565f, -0.053363f },
	{ -0.007035f, -0.182146f, -0.053957f },
	{ 0.016010f, -0.092166f, -0.060437f },
	{ -0.001230f, -0.115310f, -0.069177f },
	{ 0.008481f, -0.040767f, -0.066007f },
	{ -0.084171f, -0.286027f, -0.136499f },
	{ 0.000553f, -0.252602f, -0.126680f },
	{ 0.007723f, -0.101395f, -0.061920f },
	{ 0.001283f, -0.117790f, -0.105300f },
	{ 0.002839f, -0.177724f, -0.096924f },
	{ -0.047839f, -0.269201f, -0.159153f },
	{ 0.004988f, -0.099713f, -0.089840f },
	{ 0.013810f, -0.075526f, -0.093682f },
	{ 0.006231f, -0.074156f, -0.137810f },
	{ 0.004635f, -0.116874f, -0.118235f },
	{ 0.000884f, -0.172223f, -0.111106f },
	{ 0.003437f, -0.034830f, -0.106266f },
	{ -0.040523f, -0.225382f, -0.189236f },
	{ -0.022382f, -0.230375f, -0.175285f },
	{ -0.015902f, -0.174242f, -0.160595f },
	{ -0.002001f, -0.037624f, -0.140899f },
	{ -0.045104f, -0.213399f, -0.188850f },
	{ -0.010767f, -0.058056f, -0.173676f },
	{ -0.042156f, -0.184065f, -0.188451f },
	{ -0.024309f, -0.089708f, -0.188555f },
	{ -0.039612f, -0.114879f, -0.197422f },
};

GLfloat normals_face[][3] = {
	{ -0.224200f, -0.132900f, 0.965400f },
	{ -0.187800f, -0.072400f, 0.979500f },
	{ 0.446500f, 0.196800f, 0.872900f },
	{ 0.609600f, 0.333300f, 0.719300f },
	{ 0.188600f, 0.322800f, 0.927500f },
	{ 0.513700f, 0.658300f, 0.550200f },
	{ 0.464900f, 0.788600f, 0.402600f },
	{ -0.819200f, -0.219200f, 0.529900f },
	{ 0.192600f, 0.961900f, 0.194100f },
	{ -0.801600f, 0.166700f, -0.574200f },
	{ 0.140900f, 0.983100f, 0.116500f },
	{ -0.399400f, 0.901700f, 0.165400f },
	{ 0.301900f, -0.533200f, 0.790300f },
	{ 0.053200f, -0.119500f, 0.991400f },
	{ -0.031000f, -0.255600f, 0.966300f },
	{ -0.024500f, -0.250900f, 0.967700f },
	{ -0.082500f, -0.332900f, 0.939400f },
	{ 0.197300f, 0.275600f, 0.940800f },
	{ -0.240100f, -0.389900f, 0.889000f },
	{ 0.341800f, -0.260800f, 0.902900f },
	{ -0.166900f, -0.595000f, 0.786200f },
	{ 0.250200f, -0.181000f, 0.951100f },
	{ 0.076300f, 0.039100f, 0.996300f },
	{ 0.401700f, -0.201500f, 0.893300f },
	{ 0.188900f, 0.512900f, 0.837400f },
	{ 0.465500f, 0.094300f, 0.880000f },
	{ 0.415900f, 0.198600f, 0.887500f },
	{ 0.245700f, -0.325800f, 0.912900f },
	{ 0.551200f, 0.226700f, -0.803000f },
	{ 0.149800f, -0.654400f, 0.741200f },
	{ -0.445800f, -0.775400f, 0.447200f },
	{ 0.239400f, -0.774200f, 0.586000f },
	{ 0.817200f, -0.297100f, 0.493900f },
	{ 0.698600f, 0.015200f, 0.715300f },
	{ -0.360300f, -0.684300f, -0.633900f },
	{ 0.742800f, -0.283100f, 0.606700f },
	{ 0.625800f, 0.027000f, 0.779600f },
	{ 0.625700f, -0.324500f, 0.709400f },
	{ 0.417100f, -0.154900f, 0.895500f },
	{ 0.629600f, -0.089700f, 0.771800f },
	{ 0.454700f, -0.099600f, 0.885100f },
	{ 0.382600f, -0.219700f, 0.897400f },
	{ 0.560800f, 0.149600f, 0.814400f },
	{ -0.570400f, -0.259100f, -0.779400f },
	{ 0.392100f, -0.330400f, 0.858500f },
	{ 0.632500f, -0.104700f, 0.767500f },
	{ 0.656900f, -0.247000f, 0.712400f },
	{ 0.667900f, -0.341100f, 0.661500f },
	{ -0.602700f, -0.454900f, -0.655600f },
	{ 0.615800f, 0.056900f, 0.785800f },
	{ 0.559200f, 0.030600f, 0.828400f },
	{ 0.749900f, -0.543900f, 0.376500f },
	{ -0.183200f, -0.943000f, 0.277800f },
	{ 0.751800f, -0.150100f, 0.642100f },
	{ -0.116700f, -0.955100f, 0.272300f },
	{ 0.304000f, -0.778600f, 0.549000f },
	{ 0.250600f, -0.942900f, -0.219300f },
	{ 0.645200f, 0.028700f, 0.763500f },
	{ 0.787900f, -0.474700f, 0.392400f },
	{ -0.050600f, 0.837900f, -0.543500f },
	{ 0.628600f, -0.155900f, 0.761900f },
	{ 0.703200f, -0.138500f, 0.697300f },
	{ -0.720300f, -0.652100f, -0.236700f },
	{ 0.852700f, 0.190600f, 0.486400f },
	{ 0.484400f, 0.681100f, 0.549000f },
	{ 0.475800f, -0.431400f, 0.766500f },
	{ 0.719200f, 0.197300f, 0.666200f },
	{ -0.067500f, -0.990500f, 0.120100f },
	{ 0.408200f, -0.473800f, 0.780300f },
	{ 0.848700f, 0.150000f, 0.507200f },
	{ 0.742300f, 0.668500f, 0.046200f },
	{ 0.712900f, -0.375800f, 0.592100f },
	{ 0.525400f, -0.589700f, 0.613400f },
	{ 0.731200f, -0.246200f, 0.636100f },
	{ 0.963300f, -0.169100f, 0.208300f },
	{ -0.569300f, -0.109100f, 0.814800f },
	{ 0.977200f, 0.023300f, 0.211200f },
	{ 0.628600f, -0.155500f, 0.762000f },
	{ 0.388000f, -0.531400f, 0.753100f },
	{ 0.427800f, -0.125000f, 0.895200f },
	{ 0.097300f, -0.968400f, 0.229600f },
	{ 0.409500f, -0.535500f, 0.738600f },
	{ 0.302300f, -0.578200f, 0.757900f },
	{ 0.813100f, 0.211100f, 0.542400f },
	{ 0.476300f, -0.054500f, 0.877600f },
	{ 0.432400f, 0.345600f, 0.832800f },
	{ 0.766300f, -0.250700f, 0.591500f },
	{ 0.801600f, 0.201000f, 0.563100f },
	{ 0.386000f, 0.513100f, 0.766600f },
	{ 0.386500f, 0.512700f, 0.766600f },
	{ 0.423600f, 0.359200f, 0.831600f },
	{ 0.618200f, -0.088400f, 0.781000f },
	{ 0.070300f, -0.996000f, 0.054600f },
	{ 0.059700f, -0.993300f, 0.098800f },
	{ 0.163800f, -0.977600f, 0.132300f },
	{ 0.887100f, -0.150600f, 0.436200f },
	{ 0.861500f, 0.459700f, 0.215700f },
	{ 0.263500f, -0.964600f, 0.008400f },
	{ 0.975000f, 0.185700f, 0.121700f },
	{ 0.378800f, -0.904800f, -0.194500f },
	{ 0.974500f, -0.177400f, 0.137400f },
	{ -0.597900f, 0.201100f, -0.775900f },
	{ 0.851700f, -0.298800f, 0.430500f },
	{ 0.948300f, -0.317400f, 0.003600f },
	{ 0.944600f, 0.168500f, 0.281500f },
	{ 0.766800f, 0.641700f, -0.016700f },
	{ 0.991200f, -0.131400f, 0.013900f },
	{ 0.609300f, -0.790800f, -0.058400f },
	{ 0.280700f, -0.937500f, -0.205800f },
	{ 0.934600f, 0.344900f, -0.086800f },
	{ 0.866900f, 0.478100f, -0.141200f },
	{ 0.612700f, 0.788500f, 0.054200f },
	{ 0.986200f, 0.049000f, -0.158300f },
	{ 0.820600f, 0.544200f, -0.174300f },
	{ 0.947300f, -0.248100f, 0.202800f },
	{ 0.738700f, -0.648200f, -0.184900f },
	{ 0.936000f, -0.343800f, 0.075700f },
	{ 0.964800f, -0.017500f, -0.262500f },
	{ 0.919500f, -0.257300f, 0.297200f },
	{ 0.216700f, -0.953300f, -0.210500f },
	{ 0.875900f, -0.416800f, -0.243100f },
	{ 0.998400f, -0.037000f, 0.042400f },
	{ 0.672000f, 0.730300f, 0.122600f },
	{ 0.966700f, -0.144500f, -0.211000f },
	{ 0.972800f, -0.077300f, 0.218200f },
	{ 0.668300f, -0.565500f, -0.483300f },
	{ -0.049000f, 0.696500f, 0.715900f },
	{ 0.167800f, 0.933000f, -0.318500f },
	{ 0.074200f, -0.995300f, -0.062400f },
	{ 0.583400f, 0.631400f, 0.510800f },
	{ 0.730900f, -0.605900f, -0.314100f },
	{ 0.736700f, -0.668100f, -0.104200f },
	{ 0.978900f, -0.169300f, 0.114200f },
	{ 0.986200f, -0.163700f, 0.026100f },
	{ 0.861700f, -0.494100f, -0.115600f },
	{ 0.979400f, 0.150500f, 0.134700f },
	{ 0.917200f, -0.379300f, -0.121800f },
	{ 0.985000f, 0.038400f, 0.168000f },
	{ 0.225500f, -0.919700f, -0.321500f },
	{ 0.985900f, 0.126900f, 0.109100f },
	{ 0.934400f, -0.118600f, 0.336000f },
	{ 0.947000f, -0.309300f, 0.087100f },
	{ 0.688200f, 0.707200f, 0.162200f },
	{ 0.853700f, -0.509700f, -0.107000f },
	{ 0.282000f, -0.913000f, -0.294800f },
	{ 0.976100f, 0.054700f, 0.210400f },
	{ 0.992100f, 0.117200f, 0.043900f },
	{ 0.748300f, -0.653800f, -0.112700f },
	{ 0.898300f, -0.366200f, -0.242700f },
	{ 0.684100f, 0.706800f, 0.179900f },
	{ 0.485500f, -0.819500f, -0.304500f },
	{ 0.987900f, 0.127100f, -0.089100f },
	{ 0.917100f, -0.361300f, -0.168700f },
	{ 0.813600f, -0.573500f, 0.096000f },
	{ 0.884200f, -0.391700f, -0.254600f },
	{ 0.732700f, -0.665500f, 0.142700f },
	{ 0.991000f, 0.007000f, -0.133900f },
	{ 0.999400f, -0.033700f, 0.007900f },
	{ 0.950600f, 0.269100f, -0.154900f },
	{ 0.837500f, 0.469100f, -0.280200f },
	{ 0.943100f, -0.104600f, -0.315600f },
	{ 0.968100f, -0.033600f, 0.248500f },
	{ 0.831000f, 0.467800f, -0.301000f },
	{ 0.983400f, 0.150800f, -0.101000f },
	{ 0.576100f, -0.605700f, -0.548800f },
	{ 0.779900f, 0.072600f, -0.621600f },
	{ 0.400800f, -0.563100f, -0.722700f },
	{ 0.781900f, -0.338200f, -0.523600f },
	{ 0.907000f, 0.300900f, -0.294800f },
	{ 0.954600f, -0.152900f, -0.255800f },
	{ 0.970700f, -0.197500f, -0.136500f },
	{ 0.632600f, 0.265300f, -0.727600f },
	{ 0.705700f, 0.102000f, -0.701100f },
	{ 0.491400f, -0.037600f, -0.870100f },
	{ 0.883500f, -0.090800f, -0.459500f },
	{ 0.744800f, -0.141600f, -0.652100f },
	{ 0.831200f, -0.098300f, -0.547300f },
	{ 0.640100f, -0.121900f, -0.758600f },
	{ 0.000800f, -0.303800f, -0.952700f },
	{ 0.048200f, -0.438000f, -0.897700f },
	{ -0.380100f, 0.800500f, -0.463300f },
	{ 0.465800f, -0.242300f, 0.851000f },
	{ 0.459800f, -0.188000f, 0.867900f },
	{ 0.334000f, -0.256500f, 0.907000f },
	{ -0.470500f, 0.183400f, -0.863100f },
	{ 0.474000f, -0.188300f, 0.860100f },
	{ 0.470000f, -0.216200f, 0.855800f },
	{ 0.490400f, -0.240600f, 0.837600f },
	{ -0.673100f, -0.453400f, 0.584300f },
	{ 0.620700f, 0.783900f, -0.014600f },
	{ 0.845800f, 0.526400f, -0.086700f },
	{ 0.613300f, 0.788300f, 0.049700f },
	{ 0.585900f, 0.807400f, 0.070000f },
	{ 0.720000f, -0.341200f, 0.604200f },
	{ 0.852300f, 0.515100f, 0.091000f },
	{ -0.807700f, -0.556200f, -0.195700f },
	{ 0.623100f, 0.761900f, 0.176500f },
	{ 0.746600f, -0.304300f, 0.591600f },
};

GLuint indices_face[][3] = {
	{ 7, 10, 5 },
	{ 5, 10, 9 },
	{ 11, 15, 23 },
	{ 20, 30, 28 },
	{ 20, 21, 15 },
	{ 14, 24, 47 },
	{ 22, 47, 43 },
	{ 59, 58, 61 },
	{ 61, 58, 62 },
	{ 75, 77, 84 },
	{ 94, 81, 80 },
	{ 79, 82, 97 },
	{ 3, 6, 2 },
	{ 2, 6, 1 },
	{ 4, 9, 3 },
	{ 9, 6, 3 },
	{ 5, 9, 4 },
	{ 11, 1, 6 },
	{ 8, 10, 7 },
	{ 12, 6, 9 },
	{ 8, 13, 10 },
	{ 14, 12, 9 },
	{ 10, 24, 9 },
	{ 6, 12, 20 },
	{ 9, 24, 14 },
	{ 6, 15, 11 },
	{ 20, 15, 6 },
	{ 19, 24, 10 },
	{ 14, 18, 12 },
	{ 13, 19, 10 },
	{ 17, 13, 8 },
	{ 13, 25, 19 },
	{ 16, 20, 12 },
	{ 22, 18, 14 },
	{ 28, 27, 20 },
	{ 18, 29, 12 },
	{ 28, 30, 15 },
	{ 16, 30, 20 },
	{ 31, 32, 18 },
	{ 12, 38, 16 },
	{ 32, 37, 18 },
	{ 37, 34, 18 },
	{ 34, 35, 18 },
	{ 27, 36, 20 },
	{ 36, 21, 20 },
	{ 37, 35, 34 },
	{ 22, 35, 33 },
	{ 33, 35, 37 },
	{ 27, 30, 36 },
	{ 38, 26, 16 },
	{ 35, 29, 18 },
	{ 26, 30, 16 },
	{ 17, 40, 13 },
	{ 14, 47, 22 },
	{ 40, 25, 13 },
	{ 39, 19, 25 },
	{ 12, 29, 38 },
	{ 51, 15, 30 },
	{ 43, 35, 22 },
	{ 30, 21, 42 },
	{ 42, 51, 30 },
	{ 44, 24, 19 },
	{ 30, 48, 36 },
	{ 29, 35, 41 },
	{ 44, 47, 24 },
	{ 38, 30, 26 },
	{ 51, 46, 15 },
	{ 40, 49, 25 },
	{ 38, 48, 30 },
	{ 36, 48, 21 },
	{ 48, 42, 21 },
	{ 39, 45, 19 },
	{ 29, 41, 38 },
	{ 45, 44, 19 },
	{ 43, 41, 35 },
	{ 47, 41, 43 },
	{ 47, 50, 41 },
	{ 48, 51, 42 },
	{ 50, 48, 38 },
	{ 53, 44, 45 },
	{ 52, 53, 45 },
	{ 50, 56, 48 },
	{ 39, 55, 45 },
	{ 51, 57, 46 },
	{ 53, 59, 44 },
	{ 47, 56, 50 },
	{ 56, 51, 48 },
	{ 55, 52, 45 },
	{ 61, 44, 59 },
	{ 44, 61, 47 },
	{ 61, 56, 47 },
	{ 60, 52, 55 },
	{ 52, 60, 53 },
	{ 49, 54, 25 },
	{ 54, 39, 25 },
	{ 51, 56, 66 },
	{ 61, 64, 56 },
	{ 54, 63, 39 },
	{ 53, 67, 59 },
	{ 65, 53, 60 },
	{ 59, 62, 58 },
	{ 61, 62, 67 },
	{ 51, 66, 57 },
	{ 67, 62, 59 },
	{ 66, 68, 57 },
	{ 67, 75, 61 },
	{ 55, 73, 60 },
	{ 39, 63, 55 },
	{ 72, 65, 60 },
	{ 60, 73, 70 },
	{ 73, 71, 70 },
	{ 70, 71, 69 },
	{ 53, 65, 67 },
	{ 72, 71, 73 },
	{ 56, 76, 66 },
	{ 63, 73, 55 },
	{ 64, 76, 56 },
	{ 75, 64, 61 },
	{ 73, 65, 72 },
	{ 74, 63, 54 },
	{ 64, 92, 76 },
	{ 79, 66, 76 },
	{ 67, 77, 75 },
	{ 78, 64, 75 },
	{ 81, 78, 75 },
	{ 64, 78, 92 },
	{ 82, 79, 76 },
	{ 81, 75, 80 },
	{ 86, 80, 84 },
	{ 84, 80, 85 },
	{ 87, 76, 92 },
	{ 63, 91, 73 },
	{ 83, 65, 73 },
	{ 65, 77, 67 },
	{ 88, 92, 78 },
	{ 66, 89, 68 },
	{ 76, 87, 82 },
	{ 65, 83, 77 },
	{ 90, 95, 74 },
	{ 79, 89, 66 },
	{ 81, 94, 78 },
	{ 93, 88, 78 },
	{ 77, 94, 80 },
	{ 91, 83, 73 },
	{ 95, 63, 74 },
	{ 94, 93, 78 },
	{ 79, 97, 89 },
	{ 92, 96, 87 },
	{ 96, 97, 87 },
	{ 77, 100, 94 },
	{ 95, 91, 63 },
	{ 96, 92, 99 },
	{ 96, 98, 97 },
	{ 93, 92, 88 },
	{ 87, 97, 82 },
	{ 93, 99, 92 },
	{ 100, 93, 94 },
	{ 99, 98, 96 },
	{ 98, 89, 97 },
	{ 77, 83, 100 },
	{ 99, 100, 104 },
	{ 100, 99, 93 },
	{ 104, 100, 83 },
	{ 98, 101, 89 },
	{ 95, 103, 91 },
	{ 103, 104, 83 },
	{ 102, 103, 95 },
	{ 103, 83, 91 },
	{ 98, 107, 101 },
	{ 104, 98, 99 },
	{ 107, 105, 101 },
	{ 102, 106, 103 },
	{ 103, 108, 104 },
	{ 106, 108, 103 },
	{ 107, 98, 104 },
	{ 108, 109, 104 },
	{ 104, 109, 107 },
	{ 109, 108, 110 },
	{ 28, 15, 21 },
	{ 27, 28, 21 },
	{ 27, 21, 30 },
	{ 22, 33, 32 },
	{ 33, 37, 34 },
	{ 31, 18, 22 },
	{ 34, 37, 32 },
	{ 33, 34, 32 },
	{ 33, 32, 31 },
	{ 22, 32, 31 },
	{ 50, 38, 41 },
	{ 69, 60, 70 },
	{ 72, 60, 69 },
	{ 72, 69, 70 },
	{ 71, 72, 70 },
	{ 85, 80, 75 },
	{ 85, 75, 84 },
	{ 86, 84, 85 },
	{ 77, 86, 84 },
	{ 86, 77, 80 },
};

GLuint normal_indices_face[][3] = {
	{ 1, 1, 1 },
	{ 2, 2, 2 },
	{ 3, 3, 3 },
	{ 4, 4, 4 },
	{ 5, 5, 5 },
	{ 6, 6, 6 },
	{ 7, 7, 7 },
	{ 8, 8, 8 },
	{ 9, 9, 9 },
	{ 10, 10, 10 },
	{ 11, 11, 11 },
	{ 12, 12, 12 },
	{ 13, 13, 13 },
	{ 14, 14, 14 },
	{ 15, 15, 15 },
	{ 16, 16, 16 },
	{ 17, 17, 17 },
	{ 18, 18, 18 },
	{ 19, 19, 19 },
	{ 20, 20, 20 },
	{ 21, 21, 21 },
	{ 22, 22, 22 },
	{ 23, 23, 23 },
	{ 24, 24, 24 },
	{ 25, 25, 25 },
	{ 26, 26, 26 },
	{ 27, 27, 27 },
	{ 28, 28, 28 },
	{ 29, 29, 29 },
	{ 30, 30, 30 },
	{ 31, 31, 31 },
	{ 32, 32, 32 },
	{ 33, 33, 33 },
	{ 34, 34, 34 },
	{ 35, 35, 35 },
	{ 36, 36, 36 },
	{ 37, 37, 37 },
	{ 38, 38, 38 },
	{ 39, 39, 39 },
	{ 40, 40, 40 },
	{ 41, 41, 41 },
	{ 42, 42, 42 },
	{ 43, 43, 43 },
	{ 44, 44, 44 },
	{ 45, 45, 45 },
	{ 46, 46, 46 },
	{ 47, 47, 47 },
	{ 48, 48, 48 },
	{ 49, 49, 49 },
	{ 50, 50, 50 },
	{ 51, 51, 51 },
	{ 52, 52, 52 },
	{ 53, 53, 53 },
	{ 54, 54, 54 },
	{ 55, 55, 55 },
	{ 56, 56, 56 },
	{ 57, 57, 57 },
	{ 58, 58, 58 },
	{ 59, 59, 59 },
	{ 60, 60, 60 },
	{ 61, 61, 61 },
	{ 62, 62, 62 },
	{ 63, 63, 63 },
	{ 64, 64, 64 },
	{ 65, 65, 65 },
	{ 66, 66, 66 },
	{ 67, 67, 67 },
	{ 68, 68, 68 },
	{ 69, 69, 69 },
	{ 70, 70, 70 },
	{ 71, 71, 71 },
	{ 72, 72, 72 },
	{ 73, 73, 73 },
	{ 74, 74, 74 },
	{ 75, 75, 75 },
	{ 76, 76, 76 },
	{ 77, 77, 77 },
	{ 78, 78, 78 },
	{ 79, 79, 79 },
	{ 80, 80, 80 },
	{ 81, 81, 81 },
	{ 82, 82, 82 },
	{ 83, 83, 83 },
	{ 84, 84, 84 },
	{ 85, 85, 85 },
	{ 86, 86, 86 },
	{ 87, 87, 87 },
	{ 88, 88, 88 },
	{ 89, 89, 89 },
	{ 90, 90, 90 },
	{ 91, 91, 91 },
	{ 92, 92, 92 },
	{ 93, 93, 93 },
	{ 94, 94, 94 },
	{ 95, 95, 95 },
	{ 96, 96, 96 },
	{ 97, 97, 97 },
	{ 98, 98, 98 },
	{ 99, 99, 99 },
	{ 100, 100, 100 },
	{ 101, 101, 101 },
	{ 102, 102, 102 },
	{ 103, 103, 103 },
	{ 104, 104, 104 },
	{ 105, 105, 105 },
	{ 106, 106, 106 },
	{ 107, 107, 107 },
	{ 108, 108, 108 },
	{ 109, 109, 109 },
	{ 110, 110, 110 },
	{ 111, 111, 111 },
	{ 112, 112, 112 },
	{ 113, 113, 113 },
	{ 114, 114, 114 },
	{ 115, 115, 115 },
	{ 116, 116, 116 },
	{ 117, 117, 117 },
	{ 118, 118, 118 },
	{ 119, 119, 119 },
	{ 120, 120, 120 },
	{ 121, 121, 121 },
	{ 122, 122, 122 },
	{ 123, 123, 123 },
	{ 124, 124, 124 },
	{ 125, 125, 125 },
	{ 126, 126, 126 },
	{ 127, 127, 127 },
	{ 128, 128, 128 },
	{ 129, 129, 129 },
	{ 130, 130, 130 },
	{ 131, 131, 131 },
	{ 132, 132, 132 },
	{ 133, 133, 133 },
	{ 134, 134, 134 },
	{ 135, 135, 135 },
	{ 136, 136, 136 },
	{ 137, 137, 137 },
	{ 138, 138, 138 },
	{ 139, 139, 139 },
	{ 140, 140, 140 },
	{ 141, 141, 141 },
	{ 142, 142, 142 },
	{ 143, 143, 143 },
	{ 144, 144, 144 },
	{ 145, 145, 145 },
	{ 146, 146, 146 },
	{ 147, 147, 147 },
	{ 148, 148, 148 },
	{ 149, 149, 149 },
	{ 150, 150, 150 },
	{ 151, 151, 151 },
	{ 152, 152, 152 },
	{ 153, 153, 153 },
	{ 154, 154, 154 },
	{ 155, 155, 155 },
	{ 156, 156, 156 },
	{ 157, 157, 157 },
	{ 158, 158, 158 },
	{ 159, 159, 159 },
	{ 160, 160, 160 },
	{ 161, 161, 161 },
	{ 162, 162, 162 },
	{ 163, 163, 163 },
	{ 164, 164, 164 },
	{ 165, 165, 165 },
	{ 166, 166, 166 },
	{ 167, 167, 167 },
	{ 168, 168, 168 },
	{ 169, 169, 169 },
	{ 170, 170, 170 },
	{ 171, 171, 171 },
	{ 172, 172, 172 },
	{ 173, 173, 173 },
	{ 174, 174, 174 },
	{ 175, 175, 175 },
	{ 176, 176, 176 },
	{ 177, 177, 177 },
	{ 178, 178, 178 },
	{ 179, 179, 179 },
	{ 180, 180, 180 },
	{ 181, 181, 181 },
	{ 182, 182, 182 },
	{ 183, 183, 183 },
	{ 184, 184, 184 },
	{ 185, 185, 185 },
	{ 186, 186, 186 },
	{ 187, 187, 187 },
	{ 188, 188, 188 },
	{ 189, 189, 189 },
	{ 190, 190, 190 },
	{ 191, 191, 191 },
	{ 192, 192, 192 },
	{ 193, 193, 193 },
	{ 194, 194, 194 },
	{ 195, 195, 195 },
	{ 196, 196, 196 },
	{ 197, 197, 197 },
	{ 198, 198, 198 },
};

void drawFace() {
	glBegin(GL_TRIANGLES);
	size_t numFaces = sizeof(indices_face) / sizeof(indices_face[0]);
	for (size_t i = 0; i < numFaces; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint vIdx = indices_face[i][j] - 1;
			GLuint nIdx = normal_indices_face[i][j] - 1;

			glNormal3f(normals_face[nIdx][0],
				normals_face[nIdx][1],
				normals_face[nIdx][2]);

			glVertex3f(vertices_face[vIdx][0],
				vertices_face[vIdx][1],
				vertices_face[vIdx][2]);
		}
	}
	glEnd();
}

// Eye
void drawEye() {
	// --- Base sphere: sclera + iris ---
	glColor3f(1.0f, 1.0f, 1.0f);
	glDisable(GL_TEXTURE_2D);

	GLUquadric* eyeball = gluNewQuadric();
	gluQuadricTexture(eyeball, GL_FALSE);
	gluSphere(eyeball, 0.04, 30, 30);
	gluDeleteQuadric(eyeball);

	// --- Pupil ---
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[0]);

	glPushMatrix();
	glTranslatef(0, 0, 0.04f);
	GLUquadric* pupil = gluNewQuadric();
	gluQuadricTexture(pupil, GL_TRUE);
	glColor3f(1, 1, 1);
	gluDisk(pupil, 0.0, 0.02, 30, 1);
	gluDeleteQuadric(pupil);
	glPopMatrix();

	glDisable(GL_TEXTURE_2D);
}

// Ear
GLfloat earVertices[][3] = {
	{ -0.347546f, -0.153464f, 0.162336f },
	{ -0.354040f, -0.114257f, 0.152898f },
	{ -0.363265f, -0.159338f, 0.151692f },
	{ -0.331182f, -0.216065f, 0.136367f },
	{ -0.299403f, -0.098778f, 0.141274f },
	{ -0.318664f, -0.129781f, 0.151221f },
	{ -0.365147f, -0.138303f, 0.125714f },
	{ -0.309744f, -0.219821f, 0.133964f },
	{ -0.354362f, -0.183842f, 0.136549f },
	{ -0.327023f, -0.187542f, 0.140785f },
	{ -0.355092f, -0.182613f, 0.135442f },
	{ -0.353931f, -0.184985f, 0.134272f },
	{ -0.346648f, -0.194291f, 0.113310f },
	{ -0.321535f, -0.128257f, 0.126599f },
	{ -0.300007f, -0.203226f, 0.131016f },
	{ -0.328148f, -0.086070f, 0.143374f },
	{ -0.290047f, -0.133636f, 0.131338f },
	{ -0.306269f, -0.187674f, 0.107446f },
	{ -0.341119f, -0.091580f, 0.118594f },
	{ -0.349119f, -0.144267f, 0.103768f },
	{ -0.271561f, -0.120343f, 0.137180f },
	{ -0.344416f, -0.115214f, 0.112054f },
	{ -0.277261f, -0.077031f, 0.156744f },
	{ -0.216480f, -0.128212f, 0.152854f },
	{ -0.334135f, -0.189811f, 0.089395f },
	{ -0.269352f, -0.176654f, 0.126426f },
	{ -0.229501f, -0.183937f, 0.136322f },
	{ -0.336022f, -0.230338f, 0.096361f },
	{ -0.247016f, -0.160458f, 0.133166f },
	{ -0.213836f, -0.157007f, 0.139701f },
	{ -0.286441f, -0.161474f, 0.108625f },
	{ -0.292188f, -0.227799f, 0.079458f },
	{ -0.323518f, -0.228945f, 0.077168f },
	{ -0.286396f, -0.250075f, 0.089581f },
	{ -0.320619f, -0.248860f, 0.074733f },
	{ -0.259697f, -0.194491f, 0.104666f },
	{ -0.256495f, -0.220201f, 0.099482f },
	{ -0.208008f, -0.219766f, 0.107981f },
	{ -0.299299f, -0.253192f, 0.049153f },
	{ -0.197944f, -0.229653f, 0.113501f },
	{ -0.325699f, -0.235495f, 0.050677f },
	{ -0.188397f, -0.176558f, 0.112081f },
	{ -0.266373f, -0.229382f, 0.085128f },
	{ -0.183825f, -0.212079f, 0.099895f },
	{ -0.242839f, -0.241717f, 0.071399f },
	{ -0.266273f, -0.228207f, 0.084447f },
	{ -0.248925f, -0.219925f, 0.084588f },
	{ -0.250917f, -0.270557f, 0.054986f },
	{ -0.226063f, -0.251518f, 0.087813f },
	{ -0.187753f, -0.238238f, 0.095382f },
	{ -0.203372f, -0.247105f, 0.073014f },
	{ -0.185980f, -0.255183f, 0.088429f },
	{ -0.040523f, -0.225382f, -0.189236f },
	{ -0.129157f, -0.248933f, -0.211187f },
	{ -0.071096f, -0.219944f, -0.192238f },
	{ -0.119352f, -0.235781f, -0.212466f },
	{ -0.140251f, -0.230334f, -0.261683f },
	{ -0.141407f, -0.227486f, -0.245251f },
	{ -0.045104f, -0.213399f, -0.188850f },
	{ -0.074248f, -0.221989f, -0.226892f },
	{ -0.085228f, -0.236034f, -0.215273f },
	{ -0.097523f, -0.210986f, -0.231532f },
	{ -0.042156f, -0.184065f, -0.188451f },
	{ -0.037040f, -0.181702f, -0.205068f },
	{ -0.040038f, -0.198823f, -0.217962f },
	{ -0.066833f, -0.203304f, -0.220938f },
	{ -0.153571f, -0.211485f, -0.271011f },
	{ -0.125361f, -0.218347f, -0.266023f },
	{ -0.037222f, -0.144567f, -0.220294f },
	{ -0.091514f, -0.191857f, -0.237673f },
	{ -0.109783f, -0.215912f, -0.273466f },
	{ -0.031580f, -0.118652f, -0.222751f },
	{ -0.160346f, -0.201463f, -0.277239f },
	{ -0.054596f, -0.183756f, -0.229459f },
	{ -0.043889f, -0.102048f, -0.236249f },
	{ -0.082851f, -0.183131f, -0.251370f },
	{ -0.137234f, -0.190882f, -0.312256f },
	{ -0.114181f, -0.194151f, -0.263342f },
	{ -0.083365f, -0.160368f, -0.252177f },
	{ -0.130177f, -0.186563f, -0.273252f },
	{ -0.032591f, -0.094352f, -0.241591f },
	{ -0.025548f, -0.082678f, -0.236195f },
	{ -0.089419f, -0.174622f, -0.316819f },
	{ -0.153235f, -0.172540f, -0.305426f },
	{ -0.142668f, -0.194183f, -0.284577f },
	{ -0.142423f, -0.193530f, -0.284681f },
	{ -0.142118f, -0.194142f, -0.284845f },
	{ -0.140685f, -0.146267f, -0.298016f },
	{ -0.063781f, -0.132712f, -0.271179f },
	{ -0.103455f, -0.097567f, -0.281476f },
	{ -0.111166f, -0.145850f, -0.284609f },
	{ -0.074933f, -0.078216f, -0.270195f },
	{ -0.165997f, -0.131822f, -0.317580f },
	{ -0.116394f, -0.162939f, -0.326402f },
	{ -0.059345f, -0.116625f, -0.258952f },
	{ -0.041558f, -0.057757f, -0.244454f },
	{ -0.083477f, -0.096207f, -0.279357f },
	{ -0.093537f, -0.150267f, -0.318483f },
	{ -0.059794f, -0.032699f, -0.268286f },
	{ -0.141978f, -0.102461f, -0.308179f },
	{ -0.089291f, -0.075095f, -0.339458f },
	{ -0.120962f, -0.109972f, -0.353636f },
	{ -0.105963f, -0.087136f, -0.310750f },
	{ -0.109609f, -0.059167f, -0.299272f },
	{ -0.088910f, -0.055412f, -0.288373f },
	{ -0.138563f, -0.080579f, -0.307335f },
	{ -0.146360f, -0.053276f, -0.308564f },
	{ -0.098017f, -0.044622f, -0.295584f },
	{ -0.094688f, -0.127823f, -0.352430f },
	{ -0.091505f, -0.087141f, -0.330356f },
	{ -0.111519f, -0.073680f, -0.347296f },
};

GLfloat earNormals[][3] = {
	{ -0.582800f, 0.097700f, 0.806700f },
	{ -0.386200f, -0.437800f, 0.811900f },
	{ -0.956200f, 0.189700f, 0.222900f },
	{ -0.733200f, -0.529800f, 0.426300f },
	{ -0.941700f, -0.336300f, -0.009400f },
	{ -0.684900f, -0.563200f, 0.462300f },
	{ -0.947200f, -0.127100f, -0.294300f },
	{ -0.493000f, -0.167500f, 0.853700f },
	{ -0.489800f, -0.116000f, 0.864100f },
	{ -0.199400f, -0.425100f, 0.882900f },
	{ -0.732100f, 0.293800f, -0.614500f },
	{ -0.163800f, -0.197000f, 0.966600f },
	{ 0.075600f, 0.188000f, 0.979300f },
	{ -0.805600f, -0.433700f, 0.403600f },
	{ 0.154200f, 0.843000f, 0.515300f },
	{ -0.039900f, 0.998100f, 0.046400f },
	{ -0.260800f, -0.221900f, 0.939500f },
	{ -0.165600f, 0.358000f, 0.918900f },
	{ -0.864400f, 0.305200f, 0.399600f },
	{ -0.246200f, 0.501600f, 0.829300f },
	{ -0.739300f, -0.487600f, 0.464500f },
	{ -0.183000f, -0.032100f, 0.982600f },
	{ 0.097600f, 0.559000f, 0.823400f },
	{ -0.825200f, -0.563500f, 0.039600f },
	{ -0.540100f, -0.647600f, -0.537400f },
	{ -0.439200f, 0.021800f, -0.898100f },
	{ -0.106900f, -0.575900f, -0.810500f },
	{ -0.863900f, 0.494600f, -0.095100f },
	{ -0.908500f, -0.119700f, -0.400300f },
	{ -0.886700f, 0.155200f, -0.435600f },
	{ -0.538400f, 0.812400f, -0.224100f },
	{ 0.132300f, 0.252600f, 0.958500f },
	{ 0.237800f, 0.159700f, 0.958100f },
	{ 0.038300f, -0.374300f, 0.926500f },
	{ 0.884900f, 0.444000f, 0.140700f },
	{ -0.806200f, -0.591300f, -0.017600f },
	{ -0.947600f, -0.278400f, -0.156800f },
	{ 0.255200f, 0.148000f, 0.955500f },
	{ 0.779700f, 0.076500f, 0.621500f },
	{ 0.601800f, -0.789700f, -0.119000f },
	{ 0.327400f, -0.024300f, 0.944600f },
	{ 0.848100f, 0.047800f, 0.527700f },
	{ -0.784800f, 0.587100f, -0.198700f },
	{ -0.289200f, 0.953000f, -0.090500f },
	{ -0.162100f, -0.985900f, -0.042100f },
	{ 0.561500f, 0.751400f, 0.346600f },
	{ 0.135400f, -0.979800f, 0.147000f },
	{ 0.326500f, -0.722100f, 0.609900f },
	{ -0.815700f, -0.087900f, -0.571800f },
	{ -0.303400f, -0.425100f, 0.852800f },
	{ -0.858100f, -0.176700f, -0.482100f },
	{ -0.161900f, -0.982500f, 0.091700f },
	{ -0.274900f, -0.238600f, 0.931400f },
	{ -0.622000f, -0.733100f, -0.275100f },
	{ -0.169300f, -0.200100f, 0.965000f },
	{ -0.219900f, -0.633600f, 0.741700f },
	{ 0.256400f, -0.236200f, 0.937200f },
	{ 0.535100f, -0.166800f, 0.828200f },
	{ -0.253900f, -0.816500f, 0.518400f },
	{ -0.654500f, -0.603500f, -0.455500f },
	{ 0.108300f, -0.978000f, 0.178000f },
	{ 0.047600f, -0.080800f, 0.995600f },
	{ -0.834800f, -0.054500f, -0.547800f },
	{ -0.752900f, -0.631900f, 0.183900f },
	{ -0.057900f, -0.312000f, 0.948300f },
	{ -0.290400f, -0.694700f, 0.658100f },
	{ 0.406600f, 0.412800f, 0.815000f },
	{ -0.024800f, -0.826600f, 0.562300f },
	{ -0.770600f, -0.034400f, -0.636400f },
	{ -0.413600f, -0.785500f, 0.460400f },
	{ 0.077400f, -0.963200f, -0.257300f },
	{ 0.284500f, 0.671600f, 0.684100f },
	{ 0.524500f, -0.215100f, 0.823800f },
	{ 0.403300f, -0.406500f, 0.819800f },
	{ -0.223700f, -0.923500f, 0.311700f },
	{ -0.530200f, -0.811900f, 0.244400f },
	{ -0.323900f, -0.939600f, -0.110800f },
	{ -0.259300f, -0.954200f, -0.149500f },
	{ 0.417500f, -0.382300f, 0.824300f },
	{ 0.083600f, -0.510500f, 0.855800f },
	{ -0.100100f, -0.470800f, 0.876500f },
	{ -0.049200f, -0.383600f, 0.922200f },
	{ 0.803600f, -0.216300f, 0.554500f },
	{ -0.074200f, -0.887800f, -0.454300f },
	{ -0.111800f, -0.926500f, -0.359400f },
	{ 0.636200f, -0.528900f, -0.561800f },
	{ -0.494400f, -0.861700f, 0.114600f },
	{ 0.834200f, 0.053200f, -0.548900f },
	{ -0.440600f, -0.892900f, 0.092800f },
	{ 0.621700f, -0.188300f, -0.760300f },
	{ 0.194600f, -0.890200f, -0.411900f },
	{ 0.826500f, 0.330600f, -0.455600f },
	{ 0.987500f, -0.100900f, 0.121300f },
	{ 0.738900f, -0.080100f, -0.669000f },
	{ 0.552000f, -0.786200f, -0.277700f },
	{ 0.942100f, 0.131200f, 0.308700f },
	{ 0.039300f, -0.316600f, -0.947700f },
	{ 0.214600f, -0.974000f, -0.072400f },
	{ 0.182900f, -0.981200f, 0.061800f },
	{ 0.571700f, 0.034300f, -0.819700f },
	{ 0.782100f, 0.578000f, -0.232900f },
	{ 0.907200f, -0.356700f, -0.223300f },
	{ -0.018700f, -0.837900f, -0.545600f },
	{ 0.196100f, -0.766600f, -0.611400f },
	{ 0.966800f, -0.222400f, -0.126100f },
	{ 0.660400f, 0.422300f, -0.620900f },
	{ 0.619600f, -0.000200f, -0.784900f },
	{ 0.611900f, -0.014200f, -0.790800f },
	{ 0.799800f, -0.224400f, -0.556800f },
	{ 0.313900f, -0.929400f, -0.194100f },
	{ 0.561500f, -0.811500f, -0.161900f },
	{ -0.011000f, -0.696500f, -0.717500f },
	{ 0.638700f, -0.348800f, -0.685800f },
	{ 0.732700f, -0.248700f, -0.633500f },
	{ 0.426400f, -0.725300f, -0.540400f },
	{ 0.114300f, -0.616300f, -0.779200f },
	{ 0.832100f, -0.253500f, -0.493400f },
	{ 0.891400f, 0.091600f, -0.443900f },
	{ 0.758400f, -0.186100f, -0.624600f },
	{ 0.740300f, -0.074900f, -0.668100f },
	{ -0.098400f, -0.866500f, -0.489500f },
	{ -0.185900f, -0.463600f, -0.866300f },
	{ 0.767200f, -0.224000f, -0.601000f },
	{ 0.736700f, -0.003600f, -0.676200f },
	{ 0.512600f, 0.838300f, -0.185600f },
	{ -0.152200f, -0.887900f, -0.434100f },
	{ -0.790400f, -0.456900f, -0.408000f },
	{ 0.789000f, 0.145500f, -0.597000f },
	{ -0.228100f, -0.875800f, -0.425500f },
	{ 0.995100f, 0.019000f, -0.097400f },
	{ 0.114800f, -0.157800f, -0.980800f },
	{ 0.743000f, 0.263000f, -0.615500f },
	{ 0.672200f, 0.056700f, -0.738200f },
	{ 0.537400f, -0.175500f, -0.824900f },
	{ 0.176200f, -0.722600f, -0.668400f },
	{ 0.385600f, 0.919100f, 0.080900f },
	{ 0.852800f, 0.508900f, -0.117400f },
	{ 0.979600f, -0.147600f, -0.136500f },
	{ 0.398000f, -0.410200f, -0.820600f },
	{ 0.610700f, -0.086900f, -0.787000f },
	{ -0.804300f, -0.325100f, -0.497400f },
	{ 0.630100f, -0.021300f, -0.776300f },
	{ 0.249200f, 0.027600f, -0.968100f },
	{ 0.099800f, -0.934500f, -0.341600f },
	{ 0.482900f, -0.166900f, -0.859600f },
	{ 0.251600f, 0.044600f, -0.966800f },
	{ 0.589300f, -0.041800f, -0.806800f },
	{ -0.193100f, -0.970800f, -0.142200f },
	{ 0.924300f, -0.323200f, -0.203000f },
	{ 0.979500f, 0.157000f, -0.126300f },
	{ 0.894300f, 0.415300f, -0.166700f },
	{ 0.888600f, 0.057000f, 0.455000f },
	{ 0.790300f, 0.189400f, 0.582700f },
	{ 0.021500f, -0.603900f, -0.796800f },
	{ -0.813500f, 0.298800f, -0.498900f },
	{ -0.021800f, 0.957300f, -0.288400f },
	{ 0.981900f, 0.171500f, 0.080100f },
	{ -0.272600f, -0.458400f, -0.845900f },
	{ 0.183400f, 0.916800f, -0.354600f },
	{ 0.997100f, -0.043900f, -0.062800f },
	{ 0.989400f, -0.121100f, 0.080400f },
	{ 0.335900f, 0.076600f, -0.938800f },
	{ 0.190700f, 0.216100f, -0.957600f },
	{ -0.882900f, -0.464800f, 0.066200f },
	{ -0.915300f, -0.372800f, -0.152500f },
	{ -0.803600f, -0.578900f, 0.138500f },
	{ 0.559200f, -0.096400f, 0.823400f },
	{ 0.296600f, 0.458000f, 0.838000f },
	{ 0.170800f, -0.982900f, 0.068600f },
	{ -0.177800f, 0.368400f, 0.912500f },
	{ -0.155500f, 0.505200f, 0.848900f },
	{ -0.172200f, 0.345000f, 0.922700f },
	{ 0.355000f, -0.933600f, -0.047800f },
	{ -0.488700f, 0.872400f, -0.008200f },
	{ -0.400300f, 0.916300f, 0.012700f },
	{ 0.382000f, 0.003900f, 0.924100f },
	{ -0.181700f, -0.980500f, 0.074400f },
	{ 0.856200f, 0.349900f, -0.380100f },
	{ 0.920400f, -0.332300f, -0.205800f },
};

GLuint earIndices[][3] = {
	{ 3, 1, 2 },
	{ 4, 1, 3 },
	{ 3, 2, 7 },
	{ 4, 3, 9 },
	{ 9, 3, 12 },
	{ 12, 3, 11 },
	{ 11, 3, 13 },
	{ 22, 5, 19 },
	{ 19, 5, 23 },
	{ 5, 21, 23 },
	{ 20, 7, 22 },
	{ 17, 29, 21 },
	{ 17, 27, 29 },
	{ 31, 26, 17 },
	{ 15, 36, 18 },
	{ 28, 32, 33 },
	{ 37, 40, 36 },
	{ 43, 34, 47 },
	{ 37, 46, 43 },
	{ 43, 47, 46 },
	{ 45, 49, 47 },
	{ 47, 49, 50 },
	{ 38, 40, 44 },
	{ 57, 58, 67 },
	{ 57, 67, 77 },
	{ 85, 86, 87 },
	{ 73, 87, 67 },
	{ 67, 87, 77 },
	{ 88, 100, 102 },
	{ 102, 100, 106 },
	{ 106, 104, 111 },
	{ 1, 5, 2 },
	{ 6, 5, 1 },
	{ 4, 8, 1 },
	{ 10, 1, 8 },
	{ 13, 4, 12 },
	{ 7, 13, 3 },
	{ 6, 21, 5 },
	{ 1, 10, 14 },
	{ 1, 14, 6 },
	{ 8, 15, 10 },
	{ 18, 14, 10 },
	{ 2, 22, 7 },
	{ 2, 5, 22 },
	{ 14, 17, 6 },
	{ 18, 10, 15 },
	{ 19, 23, 16 },
	{ 17, 21, 6 },
	{ 7, 20, 25 },
	{ 21, 24, 23 },
	{ 7, 25, 13 },
	{ 32, 8, 4 },
	{ 26, 27, 17 },
	{ 13, 32, 4 },
	{ 29, 30, 21 },
	{ 31, 17, 14 },
	{ 18, 31, 14 },
	{ 37, 15, 8 },
	{ 35, 34, 28 },
	{ 25, 32, 13 },
	{ 32, 37, 8 },
	{ 18, 36, 31 },
	{ 33, 35, 28 },
	{ 31, 36, 26 },
	{ 32, 25, 33 },
	{ 26, 38, 27 },
	{ 42, 29, 27 },
	{ 29, 42, 30 },
	{ 33, 39, 35 },
	{ 36, 38, 26 },
	{ 35, 45, 34 },
	{ 38, 36, 40 },
	{ 44, 42, 27 },
	{ 38, 44, 27 },
	{ 37, 50, 40 },
	{ 41, 39, 33 },
	{ 39, 48, 35 },
	{ 47, 50, 37 },
	{ 45, 47, 34 },
	{ 48, 45, 35 },
	{ 48, 51, 45 },
	{ 52, 50, 49 },
	{ 50, 44, 40 },
	{ 49, 45, 52 },
	{ 51, 52, 45 },
	{ 54, 58, 56 },
	{ 57, 56, 58 },
	{ 61, 62, 55 },
	{ 60, 55, 62 },
	{ 57, 62, 61 },
	{ 66, 65, 59 },
	{ 59, 53, 66 },
	{ 65, 63, 59 },
	{ 60, 66, 53 },
	{ 68, 62, 57 },
	{ 64, 69, 63 },
	{ 70, 60, 62 },
	{ 64, 63, 74 },
	{ 68, 71, 62 },
	{ 70, 66, 60 },
	{ 65, 74, 63 },
	{ 62, 71, 70 },
	{ 70, 76, 66 },
	{ 76, 65, 66 },
	{ 69, 72, 63 },
	{ 71, 78, 70 },
	{ 74, 65, 79 },
	{ 76, 79, 65 },
	{ 74, 69, 64 },
	{ 78, 83, 70 },
	{ 83, 76, 70 },
	{ 84, 85, 73 },
	{ 84, 86, 85 },
	{ 86, 84, 80 },
	{ 77, 68, 57 },
	{ 89, 74, 79 },
	{ 89, 69, 74 },
	{ 89, 95, 69 },
	{ 84, 88, 80 },
	{ 91, 90, 79 },
	{ 77, 71, 68 },
	{ 90, 89, 79 },
	{ 69, 95, 72 },
	{ 72, 92, 75 },
	{ 78, 77, 80 },
	{ 94, 78, 80 },
	{ 88, 94, 80 },
	{ 95, 92, 72 },
	{ 94, 83, 78 },
	{ 83, 79, 76 },
	{ 90, 97, 89 },
	{ 89, 97, 95 },
	{ 97, 92, 95 },
	{ 100, 88, 93 },
	{ 92, 81, 75 },
	{ 98, 91, 79 },
	{ 82, 99, 96 },
	{ 103, 90, 91 },
	{ 105, 81, 92 },
	{ 105, 99, 82 },
	{ 102, 94, 88 },
	{ 82, 81, 105 },
	{ 106, 107, 104 },
	{ 103, 97, 90 },
	{ 108, 105, 104 },
	{ 107, 108, 104 },
	{ 108, 99, 105 },
	{ 103, 110, 97 },
	{ 110, 101, 97 },
	{ 79, 83, 98 },
	{ 92, 101, 105 },
	{ 98, 110, 91 },
	{ 110, 103, 91 },
	{ 94, 109, 83 },
	{ 102, 106, 111 },
	{ 104, 105, 111 },
	{ 83, 109, 98 },
	{ 94, 102, 109 },
	{ 111, 105, 101 },
	{ 98, 109, 110 },
	{ 110, 109, 101 },
	{ 111, 101, 102 },
	{ 101, 109, 102 },
	{ 9, 11, 12 },
	{ 11, 13, 12 },
	{ 12, 4, 9 },
	{ 15, 37, 36 },
	{ 32, 28, 34 },
	{ 47, 37, 32 },
	{ 32, 34, 43 },
	{ 32, 43, 46 },
	{ 47, 32, 46 },
	{ 77, 87, 73 },
	{ 86, 80, 77 },
	{ 86, 77, 73 },
	{ 85, 86, 73 },
	{ 60, 53, 55 },
	{ 77, 78, 71 },
	{ 92, 97, 101 },
};

GLuint earNormalIndices[][3] = {
	{ 1, 1, 1 },
	{ 2, 2, 2 },
	{ 3, 3, 3 },
	{ 4, 4, 4 },
	{ 5, 5, 5 },
	{ 6, 6, 6 },
	{ 7, 7, 7 },
	{ 8, 8, 8 },
	{ 9, 9, 9 },
	{ 10, 10, 10 },
	{ 11, 11, 11 },
	{ 12, 12, 12 },
	{ 13, 13, 13 },
	{ 14, 14, 14 },
	{ 15, 15, 15 },
	{ 16, 16, 16 },
	{ 17, 17, 17 },
	{ 18, 18, 18 },
	{ 19, 19, 19 },
	{ 20, 20, 20 },
	{ 21, 21, 21 },
	{ 22, 22, 22 },
	{ 23, 23, 23 },
	{ 24, 24, 24 },
	{ 25, 25, 25 },
	{ 26, 26, 26 },
	{ 27, 27, 27 },
	{ 28, 28, 28 },
	{ 29, 29, 29 },
	{ 30, 30, 30 },
	{ 31, 31, 31 },
	{ 32, 32, 32 },
	{ 33, 33, 33 },
	{ 34, 34, 34 },
	{ 35, 35, 35 },
	{ 36, 36, 36 },
	{ 37, 37, 37 },
	{ 38, 38, 38 },
	{ 39, 39, 39 },
	{ 40, 40, 40 },
	{ 41, 41, 41 },
	{ 42, 42, 42 },
	{ 43, 43, 43 },
	{ 44, 44, 44 },
	{ 45, 45, 45 },
	{ 46, 46, 46 },
	{ 47, 47, 47 },
	{ 48, 48, 48 },
	{ 49, 49, 49 },
	{ 50, 50, 50 },
	{ 51, 51, 51 },
	{ 52, 52, 52 },
	{ 53, 53, 53 },
	{ 54, 54, 54 },
	{ 55, 55, 55 },
	{ 56, 56, 56 },
	{ 57, 57, 57 },
	{ 58, 58, 58 },
	{ 59, 59, 59 },
	{ 60, 60, 60 },
	{ 61, 61, 61 },
	{ 62, 62, 62 },
	{ 63, 63, 63 },
	{ 64, 64, 64 },
	{ 65, 65, 65 },
	{ 66, 66, 66 },
	{ 67, 67, 67 },
	{ 68, 68, 68 },
	{ 69, 69, 69 },
	{ 70, 70, 70 },
	{ 71, 71, 71 },
	{ 72, 72, 72 },
	{ 73, 73, 73 },
	{ 74, 74, 74 },
	{ 75, 75, 75 },
	{ 76, 76, 76 },
	{ 77, 77, 77 },
	{ 78, 78, 78 },
	{ 79, 79, 79 },
	{ 80, 80, 80 },
	{ 81, 81, 81 },
	{ 82, 82, 82 },
	{ 83, 83, 83 },
	{ 84, 84, 84 },
	{ 85, 85, 85 },
	{ 86, 86, 86 },
	{ 87, 87, 87 },
	{ 88, 88, 88 },
	{ 89, 89, 89 },
	{ 90, 90, 90 },
	{ 91, 91, 91 },
	{ 92, 92, 92 },
	{ 93, 93, 93 },
	{ 94, 94, 94 },
	{ 95, 95, 95 },
	{ 96, 96, 96 },
	{ 97, 97, 97 },
	{ 98, 98, 98 },
	{ 99, 99, 99 },
	{ 100, 100, 100 },
	{ 101, 101, 101 },
	{ 102, 102, 102 },
	{ 103, 103, 103 },
	{ 104, 104, 104 },
	{ 105, 105, 105 },
	{ 106, 106, 106 },
	{ 107, 107, 107 },
	{ 108, 108, 108 },
	{ 109, 109, 109 },
	{ 110, 110, 110 },
	{ 111, 111, 111 },
	{ 112, 112, 112 },
	{ 113, 113, 113 },
	{ 114, 114, 114 },
	{ 115, 115, 115 },
	{ 116, 116, 116 },
	{ 117, 117, 117 },
	{ 118, 118, 118 },
	{ 119, 119, 119 },
	{ 120, 120, 120 },
	{ 121, 121, 121 },
	{ 122, 122, 122 },
	{ 123, 123, 123 },
	{ 124, 124, 124 },
	{ 125, 125, 125 },
	{ 126, 126, 126 },
	{ 127, 127, 127 },
	{ 128, 128, 128 },
	{ 129, 129, 129 },
	{ 130, 130, 130 },
	{ 131, 131, 131 },
	{ 132, 132, 132 },
	{ 133, 133, 133 },
	{ 134, 134, 134 },
	{ 135, 135, 135 },
	{ 136, 136, 136 },
	{ 137, 137, 137 },
	{ 138, 138, 138 },
	{ 139, 139, 139 },
	{ 140, 140, 140 },
	{ 141, 141, 141 },
	{ 142, 142, 142 },
	{ 143, 143, 143 },
	{ 144, 144, 144 },
	{ 145, 145, 145 },
	{ 146, 146, 146 },
	{ 147, 147, 147 },
	{ 148, 148, 148 },
	{ 149, 149, 149 },
	{ 150, 150, 150 },
	{ 151, 151, 151 },
	{ 152, 152, 152 },
	{ 153, 153, 153 },
	{ 154, 154, 154 },
	{ 155, 155, 155 },
	{ 156, 156, 156 },
	{ 157, 157, 157 },
	{ 158, 158, 158 },
	{ 159, 159, 159 },
	{ 160, 160, 160 },
	{ 161, 161, 161 },
	{ 162, 162, 162 },
	{ 163, 163, 163 },
	{ 164, 164, 164 },
	{ 165, 165, 165 },
	{ 166, 166, 166 },
	{ 167, 167, 167 },
	{ 168, 168, 168 },
	{ 169, 169, 169 },
	{ 170, 170, 170 },
	{ 171, 171, 171 },
	{ 172, 172, 172 },
	{ 173, 173, 173 },
	{ 174, 174, 174 },
	{ 175, 175, 175 },
	{ 176, 176, 176 },
	{ 177, 177, 177 },
	{ 178, 178, 178 },
	{ 179, 179, 179 },
};

void drawEar() {
	glBegin(GL_TRIANGLES);
	size_t numFaces = sizeof(earIndices) / sizeof(earIndices[0]);
	for (size_t i = 0; i < numFaces; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint vIdx = earIndices[i][j] - 1;
			GLuint nIdx = earNormalIndices[i][j] - 1;

			glNormal3f(earNormals[nIdx][0],
				earNormals[nIdx][1],
				earNormals[nIdx][2]);

			glVertex3f(earVertices[vIdx][0],
				earVertices[vIdx][1],
				earVertices[vIdx][2]);
		}
	}
	glEnd();
}

// Mouth
void drawMouthLine() {
	glLineWidth(2);
	glColor3f(1.0f, .0f, .0f);
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.05f, -0.1f, 0.21f);
	glVertex3f(0.00f, -0.12f, 0.215f);
	glVertex3f(0.05f, -0.1f, 0.21f);
	glEnd();
}

// Nose
void drawNose() {
	GLUquadric* nose = gluNewQuadric();

	glColor3f(0.36f, 0.25f, 0.20f);

	glPushMatrix();

	glTranslatef(-.008f, 0.25f, 0.22f);
	gluSphere(nose, 0.0105f, 20, 20);
	glPopMatrix();

	gluDeleteQuadric(nose);
}

// ============== Draw Body ==============

GLfloat bodyVertices[634][3] = {
	{0.065685f, 0.688249f, 0.097136f},
	{0.012688f, 0.715644f, 0.087335f},
	{0.058557f, 0.682688f, 0.095818f},
	{0.009475f, 0.706934f, 0.086741f},
	{0.055167f, 0.672821f, 0.095191f},
	{0.000292f, 0.690200f, 0.085043f},
	{0.101277f, 0.581648f, 0.103719f},
	{0.091620f, 0.619348f, 0.101933f},
	{0.084304f, 0.631578f, 0.100580f},
	{0.074344f, 0.644111f, 0.098738f},
	{0.059147f, 0.660179f, 0.095927f},
	{0.104745f, 0.460183f, 0.104360f},
	{0.103155f, 0.494042f, 0.104066f},
	{-0.006868f, 0.676923f, 0.083718f},
	{-0.014973f, 0.657955f, 0.082219f},
	{-0.019326f, 0.636941f, 0.081414f},
	{-0.020577f, 0.590960f, 0.081183f},
	{-0.014358f, 0.568072f, 0.082333f},
	{0.016152f, 0.466671f, 0.087976f},
	{0.104972f, 0.430144f, 0.104402f},
	{0.011285f, 0.440610f, 0.087076f},
	{0.091375f, 0.394881f, 0.101887f},
	{0.102000f, 0.410634f, 0.103852f},
	{0.079315f, 0.390953f, 0.099657f},
	{0.067386f, 0.388324f, 0.097451f},
	{0.055862f, 0.386420f, 0.095320f},
	{0.045378f, 0.384728f, 0.093381f},
	{0.028506f, 0.387344f, 0.090260f},
	{0.036052f, 0.385097f, 0.091656f},
	{0.020292f, 0.393508f, 0.088741f},
	{0.011463f, 0.411138f, 0.087108f},
	{0.016475f, 0.490494f, 0.088035f},
	{0.012830f, 0.510573f, 0.087361f},
	{0.103130f, 0.524670f, 0.104061f},
	{0.005207f, 0.529276f, 0.085951f},
	{0.102011f, 0.554177f, 0.103854f},
	{-0.021493f, 0.614392f, 0.081014f},
	{0.055885f, 0.677930f, 0.095324f},
	{0.004819f, 0.697948f, 0.085880f},
	{0.068153f, 0.709174f, 0.072065f},
	{0.060454f, 0.710205f, 0.069871f},
	{0.069517f, 0.700050f, 0.076953f},
	{0.065543f, 0.689905f, 0.089521f},
	{0.056951f, 0.701895f, 0.073383f},
	{0.062155f, 0.695169f, 0.080929f},
	{0.039804f, 0.712774f, 0.066567f},
	{0.050517f, 0.707335f, 0.068495f},
	{0.014435f, 0.715948f, 0.081205f},
	{0.020438f, 0.715891f, 0.073109f},
	{0.029254f, 0.715273f, 0.067259f},
	{0.073311f, 0.689327f, 0.089370f},
	{0.068565f, 0.696905f, 0.080073f},
	{0.058983f, 0.684471f, 0.088836f},
	{0.057485f, 0.688150f, 0.080500f},
	{0.053591f, 0.692615f, 0.072696f},
	{0.046651f, 0.697270f, 0.068693f},
	{0.036174f, 0.702802f, 0.066140f},
	{0.016548f, 0.706143f, 0.071551f},
	{0.010356f, 0.706907f, 0.079955f},
	{0.056006f, 0.672940f, 0.088154f},
	{0.055189f, 0.673648f, 0.079004f},
	{0.049794f, 0.676892f, 0.070764f},
	{0.041730f, 0.679650f, 0.063122f},
	{0.029924f, 0.686580f, 0.059026f},
	{0.017497f, 0.687581f, 0.057884f},
	{0.005208f, 0.684192f, 0.057602f},
	{-0.000361f, 0.686758f, 0.066764f},
	{-0.000255f, 0.689415f, 0.076752f},
	{0.017320f, 0.666510f, 0.025880f},
	{0.006239f, 0.661263f, 0.022293f},
	{-0.002800f, 0.650654f, 0.017293f},
	{-0.008882f, 0.637074f, 0.013259f},
	{-0.007450f, 0.620247f, 0.010199f},
	{0.002355f, 0.603587f, 0.007037f},
	{0.015714f, 0.597669f, 0.009199f},
	{0.027686f, 0.594539f, 0.010291f},
	{0.039270f, 0.595827f, 0.012813f},
	{0.050072f, 0.600193f, 0.014755f},
	{0.059200f, 0.607456f, 0.016099f},
	{0.065795f, 0.617290f, 0.017468f},
	{0.067615f, 0.629024f, 0.020290f},
	{0.065816f, 0.640681f, 0.023759f},
	{0.060932f, 0.651504f, 0.027575f},
	{0.002488f, 0.611725f, -0.006616f},
	{0.059215f, 0.637473f, -0.001290f},
	{0.030280f, 0.669053f, 0.029566f},
	{0.047233f, 0.663142f, 0.030773f},
	{0.022460f, 0.652700f, -0.010853f},
	{0.011672f, 0.646344f, -0.011519f},
	{0.004319f, 0.636044f, -0.011856f},
	{0.002144f, 0.623719f, -0.009565f},
	{0.007853f, 0.601812f, -0.003783f},
	{0.016896f, 0.595869f, -0.001787f},
	{0.027337f, 0.593267f, -0.000047f},
	{0.042716f, 0.594852f, 0.002571f},
	{0.054891f, 0.602810f, 0.003857f},
	{0.060187f, 0.615411f, 0.003006f},
	{0.062480f, 0.628678f, 0.000678f},
	{0.048933f, 0.647436f, -0.005004f},
	{0.034374f, 0.653342f, -0.009340f},
	{0.079598f, 0.575030f, 0.037896f},
	{0.099270f, 0.575891f, 0.059775f},
	{0.071510f, 0.628749f, 0.026106f},
	{0.076758f, 0.628020f, 0.032045f},
	{0.085592f, 0.624961f, 0.046520f},
	{0.094926f, 0.620144f, 0.085396f},
	{0.093733f, 0.622598f, 0.064862f},
	{0.072245f, 0.640570f, 0.037198f},
	{0.079393f, 0.638842f, 0.051942f},
	{0.069445f, 0.641414f, 0.029765f},
	{0.086484f, 0.633152f, 0.085929f},
	{0.084962f, 0.636273f, 0.068991f},
	{0.060598f, 0.661554f, 0.088948f},
	{0.075859f, 0.645786f, 0.087714f},
	{0.075183f, 0.648772f, 0.073155f},
	{0.061087f, 0.663488f, 0.077079f},
	{0.070429f, 0.651243f, 0.056618f},
	{0.054964f, 0.665118f, 0.062987f},
	{0.065138f, 0.652027f, 0.041878f},
	{0.062403f, 0.651809f, 0.034347f},
	{0.048366f, 0.664515f, 0.038661f},
	{0.050022f, 0.664819f, 0.047342f},
	{0.050085f, 0.582294f, 0.023944f},
	{0.044241f, 0.591786f, 0.019287f},
	{0.036573f, 0.576969f, 0.019668f},
	{0.032827f, 0.587652f, 0.016552f},
	{0.059834f, 0.563633f, 0.028746f},
	{0.042266f, 0.555552f, 0.025578f},
	{0.086156f, 0.474763f, 0.040926f},
	{0.106371f, 0.465758f, 0.083370f},
	{0.101141f, 0.471108f, 0.059938f},
	{0.051743f, 0.473952f, 0.034326f},
	{0.066141f, 0.475819f, 0.033278f},
	{0.031358f, 0.674085f, 0.039538f},
	{0.036735f, 0.675874f, 0.049871f},
	{0.016800f, 0.671803f, 0.036888f},
	{0.005750f, 0.667501f, 0.033097f},
	{-0.006971f, 0.669976f, 0.054226f},
	{-0.008945f, 0.674225f, 0.069243f},
	{-0.004765f, 0.656878f, 0.029055f},
	{-0.012513f, 0.642484f, 0.025681f},
	{-0.016424f, 0.656602f, 0.067306f},
	{-0.015191f, 0.653415f, 0.052453f},
	{-0.013774f, 0.624532f, 0.024580f},
	{-0.018177f, 0.635252f, 0.051454f},
	{-0.021356f, 0.636518f, 0.066037f},
	{-0.015124f, 0.601725f, 0.023134f},
	{-0.016541f, 0.594009f, 0.045035f},
	{-0.018648f, 0.591781f, 0.063641f},
	{0.037349f, 0.471491f, 0.040085f},
	{0.025918f, 0.549910f, 0.026623f},
	{0.020214f, 0.570217f, 0.020156f},
	{0.019905f, 0.586120f, 0.015208f},
	{0.009508f, 0.545720f, 0.034083f},
	{0.000676f, 0.570011f, 0.029085f},
	{-0.013242f, 0.567665f, 0.064552f},
	{-0.010584f, 0.567568f, 0.045633f},
	{-0.006587f, 0.544755f, 0.066901f},
	{-0.003121f, 0.543160f, 0.048648f},
	{0.025864f, 0.469445f, 0.050261f},
	{0.019595f, 0.468125f, 0.062592f},
	{0.018942f, 0.466799f, 0.076260f},
	{0.105884f, 0.437176f, 0.084762f},
	{0.100487f, 0.444332f, 0.058941f},
	{0.085719f, 0.450894f, 0.038126f},
	{0.066887f, 0.451812f, 0.028671f},
	{0.052215f, 0.450646f, 0.028925f},
	{0.038761f, 0.448501f, 0.034641f},
	{0.011944f, 0.442375f, 0.074356f},
	{0.013970f, 0.444206f, 0.059788f},
	{0.023709f, 0.446191f, 0.045541f},
	{0.093767f, 0.398058f, 0.081501f},
	{0.102685f, 0.416398f, 0.076001f},
	{0.102917f, 0.412456f, 0.088371f},
	{0.079650f, 0.391064f, 0.087008f},
	{0.067770f, 0.386154f, 0.088614f},
	{0.057077f, 0.382137f, 0.089067f},
	{0.047031f, 0.379443f, 0.088803f},
	{0.027808f, 0.382611f, 0.083637f},
	{0.019560f, 0.381220f, 0.073044f},
	{0.038174f, 0.379927f, 0.087135f},
	{0.015827f, 0.391156f, 0.078191f},
	{0.009121f, 0.411070f, 0.075128f},
	{0.010321f, 0.411730f, 0.058213f},
	{0.013103f, 0.391238f, 0.058502f},
	{0.017133f, 0.381920f, 0.058853f},
	{0.019029f, 0.393846f, 0.044258f},
	{0.021541f, 0.386160f, 0.044186f},
	{0.023181f, 0.415847f, 0.041766f},
	{0.030258f, 0.400672f, 0.035059f},
	{0.043217f, 0.406113f, 0.029362f},
	{0.055250f, 0.410121f, 0.022878f},
	{0.069378f, 0.412622f, 0.022089f},
	{0.082961f, 0.413675f, 0.027404f},
	{0.094603f, 0.413481f, 0.036043f},
	{0.099801f, 0.411120f, 0.049092f},
	{0.101279f, 0.407926f, 0.062656f},
	{0.098942f, 0.404965f, 0.074201f},
	{0.101717f, 0.419865f, 0.063427f},
	{0.098445f, 0.423136f, 0.050674f},
	{0.092715f, 0.426203f, 0.038379f},
	{0.081828f, 0.426849f, 0.029142f},
	{0.068202f, 0.426175f, 0.024093f},
	{0.053994f, 0.424306f, 0.025591f},
	{0.041494f, 0.421279f, 0.031485f},
	{0.098325f, 0.498281f, 0.061584f},
	{0.085295f, 0.498437f, 0.042890f},
	{0.065871f, 0.496911f, 0.036194f},
	{0.050769f, 0.494883f, 0.038120f},
	{0.038386f, 0.492709f, 0.043694f},
	{0.027663f, 0.490352f, 0.051845f},
	{0.022205f, 0.489477f, 0.063083f},
	{0.018486f, 0.489848f, 0.075398f},
	{0.012270f, 0.508617f, 0.073233f},
	{0.016797f, 0.507533f, 0.060139f},
	{0.024868f, 0.508623f, 0.048909f},
	{0.036438f, 0.511212f, 0.040598f},
	{0.049282f, 0.513853f, 0.035723f},
	{0.065179f, 0.517379f, 0.034865f},
	{0.083848f, 0.521960f, 0.043584f},
	{0.096836f, 0.524902f, 0.062094f},
	{0.104447f, 0.524907f, 0.082788f},
	{0.103923f, 0.552988f, 0.082957f},
	{0.003256f, 0.525731f, 0.070261f},
	{0.007564f, 0.523603f, 0.054853f},
	{0.017665f, 0.525788f, 0.041819f},
	{0.031679f, 0.530060f, 0.034560f},
	{0.046669f, 0.534751f, 0.031608f},
	{0.063965f, 0.540539f, 0.032679f},
	{0.083111f, 0.547675f, 0.042348f},
	{0.097514f, 0.550667f, 0.061228f},
	{0.104966f, 0.495566f, 0.082974f},
	{0.016782f, 0.679728f, 0.047602f},
	{0.005610f, 0.674553f, 0.044027f},
	{-0.005487f, 0.663385f, 0.040530f},
	{-0.012800f, 0.648124f, 0.039241f},
	{-0.017091f, 0.632770f, 0.038625f},
	{-0.019458f, 0.621362f, 0.040082f},
	{-0.019950f, 0.617159f, 0.049312f},
	{-0.022260f, 0.615183f, 0.064700f},
	{0.031858f, 0.393164f, 0.034459f},
	{0.055978f, 0.403466f, 0.021159f},
	{0.070137f, 0.406246f, 0.020873f},
	{0.043659f, 0.398973f, 0.027202f},
	{0.100244f, 0.401145f, 0.063892f},
	{0.101110f, 0.404642f, 0.048339f},
	{0.094955f, 0.406885f, 0.035342f},
	{0.083788f, 0.407290f, 0.026128f},
	{0.027787f, 0.680521f, 0.050206f},
	{0.025800f, 0.705416f, 0.066072f},
	{0.056442f, 0.678951f, 0.088149f},
	{0.055974f, 0.680895f, 0.079451f},
	{0.050866f, 0.684313f, 0.071783f},
	{0.043203f, 0.687739f, 0.067224f},
	{0.032228f, 0.692836f, 0.063205f},
	{0.020854f, 0.695031f, 0.062647f},
	{0.012967f, 0.694319f, 0.065191f},
	{0.007392f, 0.695898f, 0.070750f},
	{0.004744f, 0.697142f, 0.078288f},
	{0.051049f, 0.710205f, 0.120726f},
	{0.062829f, 0.689905f, 0.104195f},
	{0.049034f, 0.701895f, 0.116193f},
	{0.056592f, 0.695169f, 0.111007f},
	{0.041277f, 0.707335f, 0.118457f},
	{0.012128f, 0.715948f, 0.093683f},
	{0.014838f, 0.715891f, 0.103391f},
	{0.020978f, 0.715273f, 0.112007f},
	{0.030583f, 0.712774f, 0.116426f},
	{0.070029f, 0.689327f, 0.107115f},
	{0.056458f, 0.684471f, 0.102489f},
	{0.052078f, 0.688150f, 0.109738f},
	{0.045650f, 0.692615f, 0.115633f},
	{0.037738f, 0.697270f, 0.116890f},
	{0.027040f, 0.702802f, 0.115527f},
	{0.017328f, 0.705416f, 0.111880f},
	{0.010648f, 0.706143f, 0.103454f},
	{0.007870f, 0.706907f, 0.093392f},
	{0.053434f, 0.672940f, 0.102061f},
	{0.049399f, 0.673648f, 0.110314f},
	{0.041414f, 0.676892f, 0.116079f},
	{0.031149f, 0.679650f, 0.120332f},
	{0.018660f, 0.686580f, 0.119934f},
	{0.006646f, 0.687581f, 0.116557f},
	{-0.004931f, 0.684192f, 0.112425f},
	{-0.006855f, 0.686758f, 0.101877f},
	{-0.003184f, 0.689415f, 0.092588f},
	{-0.003984f, 0.666907f, 0.146771f},
	{-0.015757f, 0.662393f, 0.146638f},
	{-0.026625f, 0.652406f, 0.148753f},
	{-0.034528f, 0.639147f, 0.152042f},
	{-0.034971f, 0.622799f, 0.155838f},
	{-0.027977f, 0.605506f, 0.159641f},
	{-0.014210f, 0.598314f, 0.161591f},
	{-0.002776f, 0.594643f, 0.164467f},
	{0.009066f, 0.595373f, 0.165893f},
	{0.019707f, 0.598984f, 0.167418f},
	{0.029069f, 0.605573f, 0.169019f},
	{0.036228f, 0.614739f, 0.169712f},
	{0.039625f, 0.626432f, 0.167785f},
	{0.039712f, 0.638527f, 0.164265f},
	{0.036850f, 0.649807f, 0.159304f},
	{0.025517f, 0.662104f, 0.151904f},
	{0.014288f, 0.647043f, 0.186372f},
	{-0.013655f, 0.639810f, 0.194112f},
	{-0.023493f, 0.636869f, 0.190092f},
	{-0.031489f, 0.629148f, 0.186508f},
	{-0.034014f, 0.618321f, 0.182521f},
	{-0.033788f, 0.607069f, 0.178733f},
	{-0.028329f, 0.596716f, 0.177134f},
	{-0.018418f, 0.590547f, 0.178382f},
	{-0.007669f, 0.588778f, 0.181018f},
	{0.007621f, 0.589733f, 0.183599f},
	{0.018982f, 0.597156f, 0.186988f},
	{0.022442f, 0.608915f, 0.190306f},
	{0.021714f, 0.620199f, 0.193686f},
	{0.018115f, 0.627032f, 0.195684f},
	{0.008524f, 0.634854f, 0.197351f},
	{0.009488f, 0.668771f, 0.147510f},
	{-0.004258f, 0.639784f, 0.197712f},
	{-0.012548f, 0.653077f, 0.182889f},
	{-0.023123f, 0.646983f, 0.179794f},
	{-0.030440f, 0.636822f, 0.177526f},
	{-0.032027f, 0.624624f, 0.174641f},
	{-0.031134f, 0.612743f, 0.172020f},
	{-0.025465f, 0.602638f, 0.171114f},
	{-0.016345f, 0.596323f, 0.172223f},
	{-0.005927f, 0.593384f, 0.174107f},
	{0.009489f, 0.594505f, 0.176865f},
	{0.021544f, 0.602020f, 0.179752f},
	{0.026664f, 0.614416f, 0.182369f},
	{0.028530f, 0.627626f, 0.185400f},
	{0.025071f, 0.636613f, 0.186241f},
	{-0.000839f, 0.653396f, 0.185523f},
	{0.028473f, 0.597181f, 0.164129f},
	{0.067614f, 0.609025f, 0.159567f},
	{0.085612f, 0.606531f, 0.143605f},
	{0.045235f, 0.626755f, 0.164139f},
	{0.052564f, 0.626622f, 0.160776f},
	{0.066173f, 0.624961f, 0.151524f},
	{0.080335f, 0.622598f, 0.137307f},
	{0.088794f, 0.620144f, 0.118557f},
	{0.050740f, 0.639218f, 0.154125f},
	{0.045062f, 0.639646f, 0.160192f},
	{0.081100f, 0.633152f, 0.115040f},
	{0.073621f, 0.636273f, 0.130314f},
	{0.062323f, 0.638842f, 0.144244f},
	{0.071816f, 0.645786f, 0.109574f},
	{0.065978f, 0.648772f, 0.122927f},
	{0.055624f, 0.651243f, 0.136672f},
	{0.045428f, 0.650830f, 0.147734f},
	{0.040372f, 0.650325f, 0.153617f},
	{0.058006f, 0.661554f, 0.102962f},
	{0.054218f, 0.663488f, 0.114221f},
	{0.043459f, 0.664970f, 0.125091f},
	{0.033497f, 0.663946f, 0.137473f},
	{0.029156f, 0.663449f, 0.144895f},
	{0.024381f, 0.581495f, 0.159552f},
	{0.015379f, 0.591102f, 0.161402f},
	{0.010250f, 0.575173f, 0.158588f},
	{0.003983f, 0.587628f, 0.160352f},
	{0.064698f, 0.474763f, 0.156950f},
	{0.098757f, 0.465758f, 0.124544f},
	{0.085492f, 0.471108f, 0.144555f},
	{0.030202f, 0.473952f, 0.150804f},
	{0.043273f, 0.475819f, 0.156933f},
	{0.082567f, 0.550667f, 0.142053f},
	{0.097303f, 0.495566f, 0.124410f},
	{0.014027f, 0.673597f, 0.138438f},
	{0.022189f, 0.675432f, 0.130674f},
	{0.002742f, 0.679817f, 0.126017f},
	{-0.000520f, 0.672101f, 0.136238f},
	{-0.008887f, 0.675096f, 0.125678f},
	{-0.012358f, 0.668501f, 0.136282f},
	{-0.017511f, 0.669985f, 0.111228f},
	{-0.013985f, 0.674225f, 0.096492f},
	{-0.020805f, 0.664697f, 0.125542f},
	{-0.024165f, 0.658681f, 0.137031f},
	{-0.033685f, 0.644432f, 0.137776f},
	{-0.028902f, 0.649579f, 0.123958f},
	{-0.021662f, 0.656602f, 0.095628f},
	{-0.025822f, 0.653415f, 0.109939f},
	{-0.035848f, 0.625308f, 0.138780f},
	{-0.033823f, 0.632970f, 0.123342f},
	{-0.028968f, 0.635252f, 0.109804f},
	{-0.026721f, 0.636518f, 0.095049f},
	{-0.033407f, 0.598793f, 0.140344f},
	{-0.034783f, 0.618460f, 0.122566f},
	{-0.028043f, 0.615183f, 0.095974f},
	{-0.029736f, 0.594009f, 0.116383f},
	{-0.025049f, 0.591781f, 0.098254f},
	{0.018819f, 0.471491f, 0.140280f},
	{-0.004310f, 0.570217f, 0.152762f},
	{-0.009272f, 0.586968f, 0.156728f},
	{-0.019720f, 0.568852f, 0.139090f},
	{0.011733f, 0.469445f, 0.126669f},
	{-0.019675f, 0.567665f, 0.099337f},
	{-0.023959f, 0.567568f, 0.117955f},
	{0.010289f, 0.468125f, 0.112911f},
	{0.014567f, 0.466799f, 0.099915f},
	{0.098800f, 0.437176f, 0.123069f},
	{0.084525f, 0.444332f, 0.145252f},
	{0.063289f, 0.450894f, 0.159408f},
	{0.042558f, 0.451790f, 0.161576f},
	{0.028900f, 0.450640f, 0.156211f},
	{0.018294f, 0.448515f, 0.146166f},
	{0.007151f, 0.442417f, 0.099537f},
	{0.008033f, 0.446191f, 0.130306f},
	{0.086284f, 0.398055f, 0.121576f},
	{0.092672f, 0.416368f, 0.129641f},
	{0.097363f, 0.412427f, 0.117771f},
	{0.075071f, 0.391070f, 0.111395f},
	{0.064699f, 0.386153f, 0.105380f},
	{0.055143f, 0.382111f, 0.101229f},
	{0.045459f, 0.379428f, 0.098648f},
	{0.025634f, 0.382579f, 0.097871f},
	{0.014162f, 0.381209f, 0.104427f},
	{0.036545f, 0.379905f, 0.097780f},
	{0.004881f, 0.411084f, 0.098973f},
	{0.012382f, 0.391137f, 0.098963f},
	{0.003858f, 0.444258f, 0.113867f},
	{0.000008f, 0.411773f, 0.114502f},
	{0.002893f, 0.391245f, 0.115237f},
	{0.006794f, 0.381923f, 0.116203f},
	{0.003262f, 0.393865f, 0.130262f},
	{0.005587f, 0.386176f, 0.131176f},
	{0.010436f, 0.400689f, 0.142707f},
	{0.006170f, 0.415884f, 0.134067f},
	{0.020547f, 0.406118f, 0.152592f},
	{0.029528f, 0.410113f, 0.162894f},
	{0.042465f, 0.412603f, 0.168605f},
	{0.057028f, 0.413653f, 0.168425f},
	{0.070957f, 0.413458f, 0.164463f},
	{0.080429f, 0.411101f, 0.154096f},
	{0.086617f, 0.407907f, 0.141868f},
	{0.088508f, 0.404947f, 0.130139f},
	{0.087325f, 0.419831f, 0.141177f},
	{0.079776f, 0.423102f, 0.152023f},
	{0.069913f, 0.426203f, 0.161674f},
	{0.056647f, 0.426819f, 0.166377f},
	{0.042147f, 0.426151f, 0.166323f},
	{0.029364f, 0.424298f, 0.159946f},
	{0.019719f, 0.421288f, 0.150054f},
	{0.083451f, 0.498281f, 0.142011f},
	{0.064597f, 0.498437f, 0.154808f},
	{0.044063f, 0.496911f, 0.154114f},
	{0.030648f, 0.494883f, 0.146914f},
	{0.021078f, 0.492709f, 0.137280f},
	{0.013979f, 0.490352f, 0.125834f},
	{0.012902f, 0.489477f, 0.113387f},
	{0.013834f, 0.489848f, 0.100556f},
	{0.007254f, 0.508617f, 0.100354f},
	{0.006798f, 0.507533f, 0.114202f},
	{0.010319f, 0.508623f, 0.127575f},
	{0.018152f, 0.511212f, 0.139475f},
	{0.028403f, 0.513853f, 0.148620f},
	{0.042942f, 0.517379f, 0.155108f},
	{0.063493f, 0.521960f, 0.153642f},
	{0.082243f, 0.524902f, 0.141002f},
	{0.096752f, 0.524907f, 0.124399f},
	{-0.002226f, 0.525731f, 0.099906f},
	{-0.003714f, 0.523603f, 0.115836f},
	{0.001057f, 0.525788f, 0.131621f},
	{0.011548f, 0.530060f, 0.143411f},
	{0.024491f, 0.534751f, 0.151529f},
	{0.041026f, 0.540539f, 0.156715f},
	{0.062363f, 0.547675f, 0.154533f},
	{0.096323f, 0.552988f, 0.124053f},
	{-0.031390f, 0.617159f, 0.111170f},
	{0.011721f, 0.393178f, 0.143816f},
	{0.029588f, 0.403458f, 0.164750f},
	{0.042727f, 0.406228f, 0.170009f},
	{0.020181f, 0.398977f, 0.154746f},
	{0.086076f, 0.401132f, 0.140396f},
	{0.081371f, 0.404627f, 0.155291f},
	{0.071009f, 0.406868f, 0.165270f},
	{0.057320f, 0.407271f, 0.169923f},
	{0.013837f, 0.680387f, 0.127356f},
	{0.053840f, 0.678951f, 0.102222f},
	{0.050291f, 0.680895f, 0.110177f},
	{0.042779f, 0.684313f, 0.115511f},
	{0.033992f, 0.687739f, 0.117028f},
	{0.022306f, 0.692836f, 0.116856f},
	{0.011485f, 0.695031f, 0.113309f},
	{0.005029f, 0.694319f, 0.108113f},
	{0.001811f, 0.695898f, 0.100928f},
	{0.002034f, 0.697142f, 0.092941f},
	{0.036561f, 0.603651f, 0.167517f},
	{0.039921f, 0.593701f, 0.162215f},
	{0.060779f, 0.579009f, 0.157055f},
	{0.097004f, 0.580258f, 0.122861f},
	{0.105680f, 0.594561f, 0.083641f},
	{0.065497f, 0.594926f, 0.026426f},
	{0.056402f, 0.598832f, 0.020353f},
	{0.065288f, 0.605656f, 0.019942f},
	{0.070819f, 0.615951f, 0.021948f},
	{0.072586f, 0.602981f, 0.024653f},
	{0.088344f, 0.595154f, 0.036912f},
	{0.102943f, 0.592168f, 0.058873f},
	{0.102090f, 0.607047f, 0.084340f},
	{0.100423f, 0.597633f, 0.103561f},
	{0.098208f, 0.594561f, 0.124043f},
	{0.087163f, 0.592194f, 0.145825f},
	{0.065573f, 0.594759f, 0.161133f},
	{0.045740f, 0.601529f, 0.166236f},
	{0.042557f, 0.613841f, 0.167635f},
	{0.077253f, 0.614087f, 0.026622f},
	{0.090135f, 0.609412f, 0.039334f},
	{0.100913f, 0.606531f, 0.060867f},
	{0.097543f, 0.608137f, 0.103028f},
	{0.095106f, 0.607047f, 0.122106f},
	{0.050539f, 0.612708f, 0.166099f},
	{0.084880f, 0.576657f, 0.143152f},
	{0.104191f, 0.581047f, 0.083871f},
	{-0.004752f, 0.547644f, 0.084110f},
	{-0.012621f, 0.544755f, 0.099524f},
	{-0.015912f, 0.543160f, 0.117809f},
	{-0.009327f, 0.545720f, 0.135928f},
	{0.003329f, 0.549910f, 0.148763f},
	{0.018222f, 0.555552f, 0.155586f},
	{0.035762f, 0.563633f, 0.158910f},
	{0.037465f, 0.364839f, 0.100036f},
	{0.028065f, 0.366112f, 0.103168f},
	{0.021639f, 0.365662f, 0.108839f},
	{0.016382f, 0.366086f, 0.118883f},
	{0.012309f, 0.369872f, 0.133182f},
	{0.014346f, 0.375682f, 0.146762f},
	{0.021286f, 0.380776f, 0.159167f},
	{0.030216f, 0.384695f, 0.169091f},
	{0.043074f, 0.386798f, 0.174785f},
	{0.058347f, 0.387878f, 0.175146f},
	{0.070614f, 0.386450f, 0.165872f},
	{0.083451f, 0.384562f, 0.157147f},
	{0.084949f, 0.381596f, 0.142032f},
	{0.080515f, 0.376827f, 0.127345f},
	{0.073104f, 0.371697f, 0.116862f},
	{0.090472f, 0.376831f, 0.074078f},
	{0.099778f, 0.381607f, 0.061974f},
	{0.103721f, 0.384582f, 0.047312f},
	{0.094803f, 0.386470f, 0.034619f},
	{0.086604f, 0.387901f, 0.021600f},
	{0.072169f, 0.386819f, 0.016525f},
	{0.058123f, 0.384706f, 0.017312f},
	{0.046270f, 0.380775f, 0.023446f},
	{0.035365f, 0.375672f, 0.032615f},
	{0.028570f, 0.369858f, 0.044652f},
	{0.027197f, 0.366074f, 0.059581f},
	{0.028468f, 0.365652f, 0.070987f},
	{0.032488f, 0.366101f, 0.078617f},
	{0.040341f, 0.364818f, 0.084704f},
	{0.079839f, 0.371692f, 0.081185f},
	{-0.002683f, 0.617640f, 0.003362f},
	{0.005066f, 0.604197f, 0.003737f},
	{0.016268f, 0.598297f, 0.005833f},
	{0.027544f, 0.595248f, 0.007500f},
	{0.038731f, 0.595956f, 0.009875f},
	{0.049303f, 0.599607f, 0.011841f},
	{0.057772f, 0.606918f, 0.013079f},
	{0.063540f, 0.616279f, 0.013972f},
	{0.065841f, 0.627120f, 0.015549f},
	{0.065038f, 0.638558f, 0.017549f},
	{0.060643f, 0.649265f, 0.019573f},
	{0.047602f, 0.660962f, 0.020769f},
	{0.030825f, 0.666585f, 0.018838f},
	{0.017997f, 0.664448f, 0.015245f},
	{0.007323f, 0.657510f, 0.011862f},
	{-0.001300f, 0.646624f, 0.007405f},
	{-0.004931f, 0.632620f, 0.004428f},
	{0.009086f, 0.652111f, -0.001763f},
	{0.001058f, 0.641339f, -0.004547f},
	{-0.000893f, 0.627882f, -0.003854f},
	{0.001320f, 0.614604f, -0.002335f},
	{0.008013f, 0.604317f, -0.000596f},
	{0.016881f, 0.598426f, 0.001422f},
	{0.027378f, 0.595530f, 0.003621f},
	{0.038071f, 0.595685f, 0.005725f},
	{0.048315f, 0.598408f, 0.007724f},
	{0.055964f, 0.605692f, 0.008692f},
	{0.060694f, 0.614435f, 0.008927f},
	{0.063428f, 0.624064f, 0.008924f},
	{0.063875f, 0.634861f, 0.008905f},
	{0.060125f, 0.645117f, 0.008591f},
	{0.048175f, 0.656555f, 0.007096f},
	{0.031957f, 0.661968f, 0.004079f},
	{0.019414f, 0.660468f, 0.000945f},
	{0.018018f, 0.598543f, 0.170488f},
	{0.026556f, 0.605310f, 0.172005f},
	{0.032550f, 0.614083f, 0.172975f},
	{0.035867f, 0.624607f, 0.172515f},
	{0.036499f, 0.636079f, 0.170777f},
	{0.033539f, 0.647126f, 0.167931f},
	{0.022096f, 0.659613f, 0.163077f},
	{0.005848f, 0.666023f, 0.159590f},
	{-0.007471f, 0.664613f, 0.158787f},
	{-0.018893f, 0.658006f, 0.158501f},
	{-0.028932f, 0.647743f, 0.159646f},
	{-0.033723f, 0.634196f, 0.160746f},
	{-0.032673f, 0.619369f, 0.162065f},
	{-0.025887f, 0.605763f, 0.164130f},
	{-0.014807f, 0.599014f, 0.165501f},
	{-0.003802f, 0.595485f, 0.167502f},
	{0.007502f, 0.595609f, 0.168965f},
	{0.002610f, 0.662889f, 0.170678f},
	{0.018915f, 0.656670f, 0.173271f},
	{0.030376f, 0.644233f, 0.175831f},
	{0.033452f, 0.633541f, 0.176814f},
	{0.032412f, 0.622751f, 0.176910f},
	{0.029258f, 0.613251f, 0.176108f},
	{0.024283f, 0.604821f, 0.174867f},
	{0.016478f, 0.597937f, 0.173352f},
	{0.006097f, 0.595599f, 0.171837f},
	{-0.004737f, 0.595903f, 0.170295f},
	{-0.015378f, 0.599275f, 0.168938f},
	{-0.024339f, 0.605665f, 0.168010f},
	{-0.030872f, 0.616289f, 0.167470f},
	{-0.032986f, 0.629736f, 0.168085f},
	{-0.030736f, 0.643380f, 0.169145f},
	{-0.021543f, 0.653833f, 0.169009f},
	{-0.010452f, 0.661906f, 0.169662f},
	{0.001919f, 0.605538f, -0.015582f},
	{0.006856f, 0.595097f, -0.012116f},
	{0.016983f, 0.589483f, -0.009950f},
	{0.027921f, 0.587643f, -0.008370f},
	{0.043386f, 0.588933f, -0.005452f},
	{0.055322f, 0.596593f, -0.004676f},
	{0.059324f, 0.608482f, -0.006804f},
	{0.059394f, 0.619874f, -0.010175f},
	{0.055644f, 0.626261f, -0.012724f},
	{0.047401f, 0.633583f, -0.017404f},
	{0.036080f, 0.638274f, -0.022017f},
	{0.026212f, 0.638293f, -0.022598f},
	{0.015547f, 0.635474f, -0.022824f},
	{0.006522f, 0.628124f, -0.022468f},
	{0.002540f, 0.617106f, -0.019417f},
	{-0.005578f, 0.586838f, 0.158034f},
};

GLfloat bodyNormals[634][3] = {
	{0.190800f, -0.441200f, -0.876900f},
	{-0.112800f, -0.634100f, -0.765000f},
	{0.217800f, -0.478500f, -0.850700f},
	{0.088400f, -0.711700f, -0.696900f},
	{0.802600f, -0.558000f, -0.210800f},
	{0.384500f, -0.920400f, 0.071100f},
	{0.762900f, -0.631000f, 0.141100f},
	{0.801700f, -0.333800f, -0.495900f},
	{0.413700f, -0.840900f, -0.348900f},
	{0.629200f, -0.171200f, -0.758100f},
	{0.438200f, -0.609700f, -0.660400f},
	{0.374100f, -0.050700f, -0.926000f},
	{0.410500f, -0.359600f, -0.838000f},
	{0.137600f, 0.104800f, -0.984900f},
	{0.301800f, -0.212400f, -0.929400f},
	{-0.252500f, 0.181400f, -0.950400f},
	{0.058900f, 0.021300f, -0.998000f},
	{-0.206000f, 0.293900f, -0.933400f},
	{-0.616200f, 0.343700f, -0.708700f},
	{-0.560600f, 0.460700f, -0.688100f},
	{-0.812200f, 0.415800f, -0.409300f},
	{-0.816500f, 0.475600f, -0.327300f},
	{-0.901700f, 0.398900f, -0.166800f},
	{-0.076600f, -0.974600f, -0.210500f},
	{0.820500f, 0.461100f, -0.337900f},
	{0.796900f, 0.525700f, -0.297600f},
	{0.801000f, 0.549700f, -0.237000f},
	{0.858000f, 0.503700f, 0.100300f},
	{0.805000f, 0.574300f, 0.148900f},
	{0.853700f, 0.496200f, 0.157900f},
	{0.849400f, 0.505400f, -0.152100f},
	{0.805600f, 0.582800f, 0.106600f},
	{0.807000f, 0.585300f, -0.078400f},
	{0.744200f, 0.651500f, 0.147500f},
	{0.841200f, 0.517800f, 0.155600f},
	{0.743200f, 0.654800f, 0.137400f},
	{0.755600f, 0.655000f, -0.007600f},
	{0.832800f, 0.521600f, 0.185600f},
	{0.787300f, 0.613700f, -0.059300f},
	{0.702500f, 0.690700f, -0.171500f},
	{0.683500f, 0.684400f, -0.253800f},
	{0.621400f, 0.757100f, -0.201600f},
	{0.474800f, 0.858400f, -0.194400f},
	{0.689800f, 0.688100f, -0.225100f},
	{0.716000f, 0.664400f, -0.214300f},
	{0.681900f, 0.691900f, -0.237200f},
	{0.342400f, -0.115200f, -0.932500f},
	{0.381200f, -0.342000f, -0.858900f},
	{0.582700f, -0.161400f, -0.796500f},
	{0.141300f, -0.216800f, -0.965900f},
	{0.307200f, -0.193500f, -0.931800f},
	{0.140000f, 0.931000f, -0.337200f},
	{0.540700f, 0.809600f, -0.228200f},
	{0.630800f, 0.526100f, -0.570400f},
	{0.486400f, 0.777000f, -0.399600f},
	{0.765500f, 0.320500f, -0.557900f},
	{0.976900f, 0.113900f, 0.180700f},
	{0.983400f, 0.177400f, 0.037000f},
	{0.928500f, 0.271800f, -0.252900f},
	{-0.068400f, 0.703100f, -0.707800f},
	{0.213700f, 0.814500f, -0.539300f},
	{-0.074000f, 0.809200f, -0.582800f},
	{-0.460200f, 0.701600f, -0.544000f},
	{-0.388400f, 0.761200f, -0.519400f},
	{-0.867800f, 0.478200f, -0.134800f},
	{-0.826300f, 0.556100f, -0.089400f},
	{-0.708300f, 0.589100f, -0.389100f},
	{-0.876500f, 0.453300f, -0.162100f},
	{-0.759600f, 0.567300f, -0.318100f},
	{-0.715100f, 0.587200f, -0.379200f},
	{-0.703700f, 0.598700f, -0.382700f},
	{-0.474500f, 0.788700f, -0.390800f},
	{-0.711700f, 0.586500f, -0.386600f},
	{-0.896800f, 0.323000f, -0.302400f},
	{-0.882200f, 0.224100f, -0.414000f},
	{-0.933800f, 0.313200f, -0.172700f},
	{-0.944700f, 0.324400f, -0.048100f},
	{-0.915400f, 0.329700f, -0.230800f},
	{-0.906800f, 0.351800f, -0.232200f},
	{-0.972900f, 0.156900f, -0.170100f},
	{-0.962100f, 0.194200f, -0.191400f},
	{-0.969800f, 0.165600f, -0.179300f},
	{-0.988800f, 0.141700f, -0.046000f},
	{-0.834400f, -0.280500f, -0.474500f},
	{-0.852900f, -0.106000f, -0.511200f},
	{-0.536300f, -0.574100f, -0.618800f},
	{-0.983000f, -0.026800f, -0.181800f},
	{-0.997000f, -0.045600f, -0.062700f},
	{-0.994100f, -0.022900f, -0.106400f},
	{-0.984600f, 0.051300f, -0.167100f},
	{-0.173400f, -0.302700f, -0.937200f},
	{0.221600f, -0.218800f, -0.950300f},
	{-0.122400f, -0.433700f, -0.892700f},
	{0.044700f, -0.811600f, -0.582400f},
	{0.228700f, -0.399200f, -0.887900f},
	{-0.502500f, -0.408700f, -0.761900f},
	{-0.140800f, -0.354900f, -0.924200f},
	{-0.936300f, -0.305400f, -0.173200f},
	{-0.917500f, -0.397300f, -0.016700f},
	{-0.878800f, -0.448600f, -0.162600f},
	{-0.959200f, -0.263200f, -0.102900f},
	{-0.814200f, -0.418300f, -0.402700f},
	{-0.884500f, -0.276200f, -0.376000f},
	{-0.602800f, -0.348100f, -0.717900f},
	{0.983200f, 0.016800f, 0.181800f},
	{0.996800f, -0.043800f, -0.067600f},
	{0.997600f, 0.014400f, -0.067200f},
	{0.931200f, 0.038200f, -0.362400f},
	{0.905300f, 0.052600f, -0.421400f},
	{0.641300f, 0.158600f, -0.750700f},
	{0.601600f, 0.096800f, -0.792900f},
	{0.141400f, 0.158000f, -0.977300f},
	{0.196600f, 0.205100f, -0.958800f},
	{-0.244000f, 0.185900f, -0.951800f},
	{-0.230300f, 0.168200f, -0.958500f},
	{-0.540300f, 0.158900f, -0.826300f},
	{-0.512300f, 0.120900f, -0.850200f},
	{-0.975500f, 0.124500f, -0.181300f},
	{-0.981600f, 0.172800f, -0.081900f},
	{-0.976200f, 0.119900f, -0.180800f},
	{-0.981900f, 0.125400f, -0.141600f},
	{-0.923600f, 0.186900f, -0.334800f},
	{-0.951700f, 0.148100f, -0.268900f},
	{-0.720000f, 0.149300f, -0.677800f},
	{-0.790300f, 0.144900f, -0.595300f},
	{0.606000f, -0.787100f, 0.115000f},
	{0.449400f, -0.747900f, 0.488600f},
	{0.804800f, -0.526300f, 0.274400f},
	{0.255300f, -0.965900f, 0.043300f},
	{0.258600f, -0.964700f, 0.049200f},
	{0.260300f, -0.965200f, 0.027400f},
	{0.307500f, -0.794500f, 0.523700f},
	{0.097100f, -0.994600f, 0.036400f},
	{0.190800f, -0.761500f, 0.619400f},
	{-0.226100f, -0.973900f, 0.018200f},
	{-0.552900f, -0.552300f, 0.623900f},
	{-0.316800f, -0.486700f, 0.814100f},
	{-0.058900f, -0.538900f, 0.840300f},
	{-0.760400f, -0.644200f, -0.082200f},
	{-0.455200f, -0.890200f, -0.017500f},
	{-0.842800f, -0.438200f, 0.312600f},
	{-0.818100f, -0.476500f, 0.321900f},
	{-0.944800f, -0.287800f, -0.156800f},
	{-0.779200f, -0.271500f, -0.565000f},
	{-0.888200f, -0.448000f, -0.101800f},
	{-0.778900f, -0.121200f, -0.615300f},
	{-0.594600f, -0.040600f, -0.803000f},
	{-0.933800f, -0.313400f, -0.172700f},
	{-0.890000f, -0.456100f, -0.000000f},
	{-0.914600f, -0.392000f, -0.099500f},
	{-0.762400f, -0.524400f, -0.379100f},
	{-0.811900f, -0.426000f, -0.399100f},
	{-0.617700f, -0.370900f, -0.693500f},
	{-0.493800f, -0.479800f, -0.725200f},
	{-0.388000f, -0.294200f, -0.873500f},
	{-0.219600f, -0.365900f, -0.904400f},
	{-0.152000f, -0.184900f, -0.970900f},
	{0.014600f, -0.232900f, -0.972400f},
	{0.208200f, -0.070100f, -0.975600f},
	{0.312200f, -0.100100f, -0.944700f},
	{0.647400f, 0.014600f, -0.762000f},
	{0.648000f, -0.046500f, -0.760200f},
	{0.883300f, 0.012900f, -0.468700f},
	{0.890000f, -0.055300f, -0.452500f},
	{0.991100f, 0.016600f, -0.132300f},
	{0.995900f, -0.002400f, -0.090400f},
	{0.983200f, 0.018900f, 0.181800f},
	{0.983100f, 0.020300f, 0.181900f},
	{0.994600f, 0.040000f, -0.095600f},
	{0.983000f, 0.025600f, 0.181800f},
	{0.892300f, 0.076900f, -0.444800f},
	{0.614400f, 0.061300f, -0.786600f},
	{0.119100f, 0.020900f, -0.992700f},
	{-0.260700f, -0.005400f, -0.965400f},
	{-0.502000f, -0.022400f, -0.864600f},
	{-0.762900f, -0.059600f, -0.643700f},
	{-0.968500f, -0.146400f, -0.201500f},
	{-0.925800f, -0.098000f, -0.365100f},
	{-0.974500f, -0.133900f, -0.180200f},
	{0.400800f, -0.465900f, -0.788900f},
	{0.629800f, -0.513700f, -0.582700f},
	{0.441200f, -0.327900f, -0.835400f},
	{0.755600f, -0.148300f, -0.638000f},
	{0.874700f, 0.140900f, -0.463700f},
	{0.635600f, 0.009800f, -0.771900f},
	{0.850900f, 0.372300f, -0.370700f},
	{0.766800f, 0.246800f, -0.592600f},
	{0.795900f, 0.467400f, -0.384700f},
	{-0.107300f, 0.851500f, -0.513300f},
	{0.238200f, 0.856500f, -0.457900f},
	{-0.186500f, 0.922800f, -0.337300f},
	{-0.380800f, 0.792100f, -0.477100f},
	{-0.934400f, 0.075000f, -0.348300f},
	{0.327200f, -0.834400f, -0.443500f},
	{0.352000f, -0.433800f, -0.829400f},
	{0.531200f, -0.761300f, -0.371700f},
	{-0.973100f, -0.143900f, -0.180000f},
	{-0.979800f, -0.165700f, -0.112000f},
	{-0.954000f, -0.229300f, -0.193100f},
	{0.781100f, 0.357200f, -0.512200f},
	{0.118200f, 0.962400f, -0.244700f},
	{0.489700f, 0.846200f, -0.210200f},
	{0.780600f, 0.584800f, -0.220500f},
	{0.934100f, 0.274100f, -0.228600f},
	{0.946300f, -0.021600f, -0.322500f},
	{0.861300f, -0.333300f, -0.383500f},
	{0.756500f, -0.623900f, -0.196000f},
	{0.514100f, -0.855400f, 0.062200f},
	{0.195800f, -0.980500f, -0.019300f},
	{-0.199500f, -0.753100f, -0.627000f},
	{-0.087300f, -0.985400f, -0.146400f},
	{-0.555100f, -0.694200f, -0.458300f},
	{-0.353200f, -0.920300f, -0.168300f},
	{-0.845000f, -0.282300f, -0.454100f},
	{-0.891900f, 0.094000f, -0.442300f},
	{-0.767500f, 0.520100f, -0.374800f},
	{-0.562700f, 0.754000f, -0.338900f},
	{-0.256500f, 0.929600f, -0.264700f},
	{-0.293500f, 0.169000f, -0.940900f},
	{0.132200f, 0.223000f, -0.965800f},
	{-0.286100f, 0.193500f, -0.938400f},
	{-0.472100f, 0.142800f, -0.869900f},
	{-0.501500f, 0.146600f, -0.852700f},
	{-0.555300f, 0.035400f, -0.830900f},
	{0.917300f, -0.379200f, 0.121800f},
	{0.978400f, -0.088100f, 0.187000f},
	{0.995200f, -0.098100f, 0.007100f},
	{0.966600f, 0.130700f, -0.220500f},
	{0.958100f, 0.150900f, -0.243500f},
	{0.809800f, 0.115900f, -0.575100f},
	{0.786500f, 0.160200f, -0.596400f},
	{0.484800f, 0.195800f, -0.852400f},
	{0.485100f, 0.247400f, -0.838700f},
	{0.125000f, 0.184300f, -0.974900f},
	{0.502800f, -0.244300f, 0.829200f},
	{-0.510600f, -0.207500f, 0.834400f},
	{-0.652800f, -0.368600f, 0.661800f},
	{-0.848400f, -0.527700f, -0.042200f},
	{-0.808500f, -0.415500f, -0.416800f},
	{-0.682100f, -0.137500f, -0.718200f},
	{-0.547000f, 0.059900f, -0.835000f},
	{-0.295600f, 0.155400f, -0.942600f},
	{0.113300f, 0.222600f, -0.968300f},
	{0.564200f, 0.188100f, -0.804000f},
	{0.852900f, 0.050800f, -0.519500f},
	{0.982200f, 0.082300f, -0.169200f},
	{0.925300f, -0.131100f, 0.356000f},
	{0.683300f, -0.292700f, 0.668800f},
	{0.317000f, 0.615700f, -0.721400f},
	{0.965900f, -0.253700f, -0.050900f},
	{0.939000f, -0.297000f, 0.173600f},
	{0.917800f, -0.126600f, -0.376200f},
	{0.677100f, -0.056500f, -0.733700f},
	{0.500000f, 0.119800f, -0.857700f},
	{0.262600f, 0.312200f, -0.913000f},
	{-0.117300f, 0.491100f, -0.863200f},
	{-0.370600f, 0.610000f, -0.700400f},
	{-0.624600f, 0.603000f, -0.496200f},
	{-0.851100f, 0.500800f, -0.157400f},
	{-0.823900f, 0.531400f, -0.197100f},
	{-0.845600f, 0.510400f, -0.156400f},
	{0.674200f, -0.557900f, 0.484000f},
	{0.303400f, -0.836700f, 0.456000f},
	{0.571300f, -0.333800f, 0.749800f},
	{0.448200f, -0.373500f, 0.812200f},
	{0.316500f, -0.171200f, 0.933000f},
	{0.162000f, -0.260500f, 0.951800f},
	{0.018200f, -0.050800f, 0.998500f},
	{-0.050500f, -0.212400f, 0.975900f},
	{-0.223700f, 0.104800f, 0.969000f},
	{-0.301900f, 0.021300f, 0.953100f},
	{-0.575700f, 0.181400f, 0.797300f},
	{-0.526300f, 0.293900f, 0.797900f},
	{-0.828900f, 0.343600f, 0.441400f},
	{-0.769600f, 0.460700f, 0.442100f},
	{-0.904800f, 0.415900f, 0.091800f},
	{-0.879500f, 0.475600f, 0.013600f},
	{-0.897500f, 0.408600f, -0.166000f},
	{-0.353800f, 0.648800f, 0.673700f},
	{-0.646000f, 0.610500f, 0.458300f},
	{-0.619900f, 0.588000f, 0.519600f},
	{-0.904300f, 0.328600f, 0.272500f},
	{-0.923000f, 0.353000f, 0.153500f},
	{-0.999300f, 0.030900f, -0.020100f},
	{-0.975400f, 0.111400f, -0.190200f},
	{-0.896400f, -0.222600f, -0.383200f},
	{-0.845500f, -0.172700f, -0.505300f},
	{-0.545400f, -0.482200f, -0.685600f},
	{-0.504000f, -0.494500f, -0.708100f},
	{-0.221600f, -0.684300f, -0.694700f},
	{-0.166900f, -0.717200f, -0.676600f},
	{0.016200f, -0.831400f, -0.555400f},
	{0.069700f, -0.838100f, -0.541000f},
	{0.347800f, -0.810200f, -0.471900f},
	{0.345900f, -0.870100f, -0.351200f},
	{0.761700f, -0.626200f, -0.166400f},
	{0.791500f, -0.610100f, 0.036100f},
	{0.925600f, -0.258200f, 0.276800f},
	{0.864100f, -0.309600f, 0.396800f},
	{0.811600f, -0.023200f, 0.583800f},
	{0.806500f, 0.016500f, 0.591000f},
	{0.593900f, 0.293800f, 0.749000f},
	{0.623300f, 0.368300f, 0.689800f},
	{0.031500f, 0.745900f, 0.665300f},
	{-0.358100f, 0.727900f, 0.584700f},
	{-0.003100f, 0.659600f, 0.751600f},
	{0.375600f, 0.604400f, 0.702600f},
	{0.360900f, 0.515200f, 0.777300f},
	{-0.954700f, -0.296900f, -0.019600f},
	{-0.698600f, -0.657100f, 0.283200f},
	{-0.707900f, -0.664600f, -0.239100f},
	{0.727700f, -0.624600f, 0.283400f},
	{0.460300f, -0.880300f, 0.114900f},
	{0.623300f, -0.656800f, 0.424300f},
	{0.593000f, 0.521300f, 0.613700f},
	{0.613800f, 0.459200f, 0.642200f},
	{0.636800f, 0.554400f, 0.535900f},
	{0.837200f, 0.503700f, 0.213200f},
	{0.790400f, 0.582800f, 0.188600f},
	{0.738800f, 0.505400f, 0.445800f},
	{0.725600f, 0.585300f, 0.361800f},
	{0.747700f, 0.651500f, 0.128500f},
	{0.844100f, 0.521500f, 0.124500f},
	{0.702900f, 0.655000f, 0.277300f},
	{0.711800f, 0.614900f, 0.339500f},
	{0.572300f, 0.692900f, 0.438700f},
	{0.534700f, 0.682700f, 0.497900f},
	{0.506900f, 0.744000f, 0.435300f},
	{0.526000f, 0.680200f, 0.510500f},
	{0.038300f, -0.425000f, 0.904400f},
	{0.334100f, -0.785300f, 0.521200f},
	{0.124300f, -0.847300f, 0.516400f},
	{-0.096000f, -0.400600f, 0.911200f},
	{-0.200400f, -0.811300f, 0.549200f},
	{0.043500f, -0.324100f, 0.945000f},
	{-0.010900f, -0.105000f, 0.994400f},
	{0.297400f, -0.179200f, 0.937800f},
	{-0.045100f, -0.170600f, 0.984300f},
	{-0.212700f, -0.215000f, 0.953200f},
	{0.380600f, 0.515700f, 0.767600f},
	{0.329100f, 0.757700f, 0.563600f},
	{0.514800f, 0.316000f, 0.796900f},
	{0.931700f, 0.177300f, 0.317100f},
	{0.775800f, 0.270600f, 0.570100f},
	{0.024400f, 0.802200f, 0.596600f},
	{-0.316200f, 0.701600f, 0.638600f},
	{-0.247700f, 0.813800f, 0.525700f},
	{-0.623500f, 0.703700f, 0.340600f},
	{-0.514700f, 0.785800f, 0.342900f},
	{-0.858600f, 0.478200f, -0.184500f},
	{-0.800600f, 0.589100f, 0.110000f},
	{-0.803600f, 0.556100f, -0.212100f},
	{-0.820700f, 0.571300f, 0.010200f},
	{-0.774400f, 0.627000f, 0.084700f},
	{-0.899400f, 0.324400f, -0.293000f},
	{-0.932900f, 0.332800f, -0.137800f},
	{-0.914100f, 0.382400f, -0.135200f},
	{-0.965500f, 0.148900f, -0.213500f},
	{-0.964200f, 0.161800f, -0.210200f},
	{-0.939900f, 0.141700f, -0.310700f},
	{-0.953500f, -0.045600f, -0.298000f},
	{-0.966800f, -0.014700f, -0.255000f},
	{-0.984200f, -0.036100f, -0.173600f},
	{-0.453600f, -0.327800f, 0.828700f},
	{-0.135300f, -0.216200f, 0.966900f},
	{-0.282700f, -0.448000f, 0.848200f},
	{-0.496700f, -0.772800f, 0.395100f},
	{-0.915600f, -0.347500f, 0.202200f},
	{-0.730300f, -0.571200f, 0.374700f},
	{-0.736500f, -0.421100f, 0.529400f},
	{-0.462000f, -0.354900f, 0.812700f},
	{-0.862800f, -0.397300f, -0.312500f},
	{-0.932600f, -0.263200f, -0.246900f},
	{-0.904300f, -0.418300f, 0.084900f},
	{-0.959500f, -0.281300f, 0.015000f},
	{0.906200f, -0.048400f, 0.420000f},
	{0.979700f, -0.079600f, 0.183800f},
	{0.907600f, 0.014400f, 0.419600f},
	{0.740300f, 0.036400f, 0.671300f},
	{0.694700f, 0.052600f, 0.717400f},
	{0.331800f, 0.158800f, 0.929900f},
	{-0.217800f, 0.158000f, 0.963100f},
	{0.278200f, 0.096800f, 0.955600f},
	{-0.568000f, 0.186100f, 0.801700f},
	{-0.152500f, 0.206300f, 0.966500f},
	{-0.792700f, 0.173100f, 0.584500f},
	{-0.550600f, 0.170900f, 0.817100f},
	{-0.945900f, 0.168700f, -0.277000f},
	{-0.967400f, 0.127900f, -0.218400f},
	{-0.981800f, 0.189600f, -0.010900f},
	{-0.984700f, 0.149700f, -0.089200f},
	{-0.916500f, 0.143200f, 0.373500f},
	{-0.952800f, 0.155300f, 0.260700f},
	{-0.775300f, 0.115000f, 0.621000f},
	{0.598700f, -0.745600f, -0.292700f},
	{0.850500f, -0.525000f, 0.031400f},
	{0.483600f, -0.787400f, -0.382300f},
	{0.397300f, -0.742800f, -0.538800f},
	{-0.324300f, -0.561700f, -0.761200f},
	{-0.055000f, -0.499000f, -0.864900f},
	{-0.690000f, -0.448100f, -0.568400f},
	{-0.643400f, -0.455900f, -0.615000f},
	{-0.935000f, -0.291900f, -0.201200f},
	{-0.864400f, -0.444200f, -0.235400f},
	{-0.929400f, -0.272700f, 0.248900f},
	{-0.946100f, -0.125300f, 0.298600f},
	{-0.839900f, -0.041500f, 0.541200f},
	{-0.812100f, 0.033400f, 0.582500f},
	{-0.831100f, -0.456100f, -0.318300f},
	{-0.885100f, -0.435700f, -0.163700f},
	{-0.889700f, -0.392000f, -0.234200f},
	{-0.847600f, -0.524400f, 0.081400f},
	{-0.824900f, -0.370900f, 0.426700f},
	{-0.901000f, -0.426000f, 0.082300f},
	{-0.674700f, -0.294200f, 0.677000f},
	{-0.720500f, -0.479800f, 0.500600f},
	{-0.489200f, -0.184900f, 0.852300f},
	{-0.528500f, -0.365900f, 0.766000f},
	{-0.154500f, -0.070100f, 0.985500f},
	{-0.334100f, -0.232900f, 0.913300f},
	{0.332000f, 0.014600f, 0.943200f},
	{-0.046300f, -0.100100f, 0.993900f},
	{0.657200f, 0.012900f, 0.753600f},
	{0.336800f, -0.043900f, 0.940600f},
	{0.878200f, 0.016600f, 0.478000f},
	{0.661900f, -0.050000f, 0.747900f},
	{0.898700f, -0.004400f, 0.438500f},
	{0.894600f, 0.040000f, 0.445000f},
	{0.674200f, 0.076900f, 0.734500f},
	{0.292400f, 0.061300f, 0.954300f},
	{-0.243800f, 0.020900f, 0.969600f},
	{-0.588700f, -0.005400f, 0.808300f},
	{-0.778000f, -0.022400f, 0.627900f},
	{-0.942700f, -0.059600f, 0.328300f},
	{-0.995100f, -0.098000f, 0.009800f},
	{-0.976500f, -0.146400f, -0.158200f},
	{0.662400f, 0.088400f, 0.743900f},
	{0.259300f, 0.014900f, 0.965700f},
	{0.451300f, 0.229900f, 0.862300f},
	{0.683800f, 0.321400f, 0.655100f},
	{0.583800f, 0.442600f, 0.680600f},
	{0.627800f, 0.628400f, 0.459300f},
	{0.571600f, 0.665800f, 0.479500f},
	{0.420900f, 0.837100f, 0.349400f},
	{0.453100f, 0.790500f, 0.412100f},
	{0.066200f, 0.927800f, 0.367100f},
	{-0.224300f, 0.863700f, 0.451400f},
	{-0.235500f, 0.935400f, 0.263600f},
	{-0.464800f, 0.823600f, 0.325100f},
	{-0.524800f, 0.822400f, 0.219800f},
	{-0.750700f, 0.648100f, 0.128000f},
	{-0.758900f, 0.635900f, 0.140400f},
	{-0.931500f, 0.362900f, -0.023900f},
	{-0.954300f, 0.275500f, 0.115800f},
	{-0.999800f, 0.010800f, -0.016300f},
	{-0.977800f, -0.096200f, 0.185900f},
	{-0.955100f, -0.165700f, -0.245800f},
	{0.075000f, -0.441500f, 0.894100f},
	{0.485500f, 0.354300f, 0.799200f},
	{-0.966600f, -0.216500f, -0.137600f},
	{-0.605900f, 0.169300f, 0.777400f},
	{-0.217500f, 0.223000f, 0.950200f},
	{-0.226700f, 0.184800f, 0.956300f},
	{-0.748000f, 0.142500f, 0.648200f},
	{-0.598600f, 0.193700f, 0.777300f},
	{-0.769800f, 0.146600f, 0.621200f},
	{0.902300f, -0.376700f, 0.209600f},
	{0.981300f, -0.087500f, 0.171400f},
	{0.934200f, -0.096500f, 0.343500f},
	{0.825900f, 0.130800f, 0.548400f},
	{0.810600f, 0.152300f, 0.565400f},
	{0.553400f, 0.116200f, 0.824800f},
	{0.152200f, 0.196400f, 0.968600f},
	{0.526100f, 0.160700f, 0.835100f},
	{0.156700f, 0.247600f, 0.956100f},
	{0.770800f, -0.244300f, -0.588300f},
	{0.179600f, -0.560500f, -0.808500f},
	{-0.217200f, -0.157500f, -0.963300f},
	{-0.386800f, -0.324200f, -0.863300f},
	{-0.809500f, -0.519000f, -0.274500f},
	{-0.904400f, -0.415300f, 0.097800f},
	{-0.892500f, -0.138400f, 0.429300f},
	{-0.806600f, 0.059700f, 0.588100f},
	{-0.609200f, 0.155400f, 0.777700f},
	{-0.236200f, 0.222300f, 0.945900f},
	{0.243200f, 0.187400f, 0.951700f},
	{0.614000f, 0.050000f, 0.787700f},
	{0.858900f, 0.081500f, 0.505600f},
	{0.991200f, -0.132000f, -0.004700f},
	{0.876500f, -0.294500f, -0.380900f},
	{0.036200f, 0.608600f, 0.792700f},
	{0.107500f, 0.847000f, 0.520700f},
	{0.883900f, -0.253700f, 0.393000f},
	{0.722600f, -0.126600f, 0.679600f},
	{0.369900f, -0.056500f, 0.927300f},
	{0.160100f, 0.119800f, 0.979800f},
	{-0.081300f, 0.312200f, 0.946500f},
	{-0.418300f, 0.491100f, 0.764100f},
	{-0.596600f, 0.610000f, 0.521500f},
	{-0.760700f, 0.603000f, 0.240000f},
	{-0.839900f, 0.531400f, -0.110600f},
	{0.278900f, 0.623500f, -0.730400f},
	{0.569000f, 0.602200f, -0.560000f},
	{0.595900f, 0.486500f, -0.639000f},
	{-0.076000f, 0.645500f, -0.760000f},
	{0.237200f, 0.741800f, -0.627200f},
	{-0.472700f, 0.604400f, -0.641300f},
	{-0.157700f, 0.721600f, -0.674100f},
	{-0.386900f, 0.627800f, -0.675400f},
	{-0.778500f, 0.321500f, -0.539000f},
	{-0.819200f, 0.397700f, -0.413100f},
	{-0.958800f, 0.014000f, -0.283600f},
	{-0.988300f, 0.121200f, -0.092700f},
	{-0.964700f, -0.251300f, 0.078300f},
	{-0.960500f, -0.181900f, 0.210700f},
	{-0.728600f, -0.511000f, 0.456100f},
	{-0.705500f, -0.520300f, 0.481200f},
	{-0.411100f, -0.711600f, 0.569700f},
	{-0.370700f, -0.745400f, 0.554000f},
	{-0.166900f, -0.824900f, 0.540100f},
	{0.169300f, -0.791400f, 0.587300f},
	{-0.129300f, -0.825800f, 0.548900f},
	{0.657000f, -0.590600f, 0.468600f},
	{0.222200f, -0.852600f, 0.472900f},
	{0.970400f, -0.217700f, 0.104400f},
	{0.773700f, -0.578500f, 0.258200f},
	{0.961600f, 0.062800f, -0.267200f},
	{0.959500f, -0.271900f, -0.073500f},
	{0.775500f, 0.329100f, -0.538900f},
	{0.951800f, 0.054800f, -0.301700f},
	{0.795600f, 0.376600f, -0.474600f},
	{0.838200f, 0.202000f, 0.506600f},
	{0.684000f, 0.471300f, 0.556800f},
	{0.835300f, 0.127900f, 0.534800f},
	{0.711100f, 0.532500f, 0.459200f},
	{0.414400f, 0.762900f, 0.496200f},
	{0.084300f, 0.961000f, 0.263400f},
	{0.070500f, 0.909000f, 0.410800f},
	{-0.287800f, 0.945000f, 0.155400f},
	{-0.340300f, 0.884400f, 0.319500f},
	{-0.611600f, 0.780000f, 0.132500f},
	{-0.647200f, 0.720200f, 0.249700f},
	{-0.821500f, 0.559600f, 0.109900f},
	{-0.882300f, 0.429600f, 0.192100f},
	{-0.979100f, 0.133200f, 0.153500f},
	{-0.991000f, 0.009500f, 0.133400f},
	{-0.951400f, -0.240300f, 0.192600f},
	{-0.435300f, -0.898400f, 0.058200f},
	{-0.382700f, -0.839500f, -0.385800f},
	{-0.122300f, -0.955300f, -0.269200f},
	{-0.180600f, -0.973900f, 0.137800f},
	{0.121000f, -0.981100f, -0.151000f},
	{0.127100f, -0.986800f, 0.100000f},
	{0.458700f, -0.888000f, 0.031600f},
	{0.749400f, -0.426800f, 0.506200f},
	{0.682100f, -0.382200f, 0.623400f},
	{0.827400f, -0.189400f, 0.528800f},
	{0.802500f, -0.091400f, 0.589600f},
	{0.380700f, -0.542000f, 0.749200f},
	{0.092200f, -0.319500f, 0.943100f},
	{0.391100f, -0.173300f, 0.903900f},
	{0.114800f, -0.278600f, 0.953500f},
	{0.735300f, -0.036300f, 0.676800f},
	{0.933500f, -0.061300f, 0.353300f},
	{0.948200f, 0.086800f, 0.305500f},
	{0.983300f, 0.010500f, 0.181600f},
	{0.968800f, 0.171400f, 0.179200f},
	{0.995000f, 0.085000f, 0.052300f},
	{0.997700f, -0.068000f, -0.006600f},
	{0.939800f, -0.044800f, -0.338900f},
	{0.894700f, -0.147200f, -0.421600f},
	{0.670000f, -0.154400f, -0.726100f},
	{0.491400f, -0.289200f, -0.821500f},
	{0.671700f, 0.066000f, -0.737800f},
	{0.802700f, 0.196400f, -0.563200f},
	{0.922900f, 0.303700f, -0.236600f},
	{0.928200f, 0.363200f, 0.080700f},
	{0.895700f, 0.363200f, 0.256600f},
	{0.762700f, 0.289900f, 0.578100f},
	{0.289400f, 0.107500f, 0.951100f},
	{0.551800f, 0.190900f, 0.811800f},
	{0.485600f, -0.189000f, 0.853500f},
	{0.911700f, 0.374800f, 0.168600f},
	{0.690000f, -0.137400f, 0.710700f},
	{-0.970100f, -0.192300f, -0.148000f},
	{-0.992800f, -0.099900f, 0.066400f},
	{-0.909100f, -0.111600f, -0.401300f},
	{-0.999500f, 0.010400f, -0.030600f},
	{-0.886200f, 0.103100f, 0.451800f},
	{-0.758200f, 0.089800f, 0.645800f},
	{-0.595800f, 0.120100f, 0.794100f},
	{-0.234400f, 0.157400f, 0.959300f},
	{0.522100f, 0.183800f, 0.832800f},
	{0.163100f, 0.177300f, 0.970500f},
	{0.773500f, 0.097700f, 0.626300f},
	{0.868200f, -0.010400f, 0.496100f},
	{0.896300f, -0.181200f, 0.404800f},
	{0.876500f, -0.329000f, 0.351400f},
	{0.945000f, -0.326800f, -0.012400f},
	{0.909600f, -0.376500f, 0.176000f},
	{0.982400f, -0.175200f, -0.065000f},
	{0.987200f, -0.007300f, -0.159100f},
	{0.944000f, 0.099400f, -0.314700f},
	{0.783800f, 0.184300f, -0.593000f},
	{0.116600f, 0.156600f, -0.980800f},
	{0.495000f, 0.177100f, -0.850700f},
	{-0.280200f, 0.119300f, -0.952500f},
	{-0.482900f, 0.088600f, -0.871200f},
	{-0.672800f, 0.102400f, -0.732700f},
	{-0.944600f, 0.016600f, -0.327900f},
	{-0.900900f, -0.335700f, -0.275000f},
	{-0.721300f, -0.692100f, 0.027300f},
	{-0.445600f, -0.857200f, 0.258100f},
	{-0.177500f, -0.954000f, 0.241700f},
	{0.093600f, -0.973500f, 0.208500f},
	{0.474000f, -0.871500f, 0.125400f},
	{0.804400f, -0.593800f, -0.016500f},
	{0.889800f, -0.391200f, -0.235100f},
	{0.956800f, -0.148900f, -0.249600f},
	{0.949400f, 0.173800f, -0.261600f},
	{0.796200f, 0.505400f, -0.332600f},
	{0.519000f, 0.775200f, -0.360100f},
	{0.162400f, 0.906900f, -0.388800f},
	{-0.247700f, 0.863800f, -0.438700f},
	{-0.559800f, 0.689000f, -0.460400f},
	{-0.789500f, 0.384400f, -0.478500f},
	{-0.894900f, -0.031700f, -0.445100f},
	{0.443100f, 0.823300f, 0.354700f},
	{-0.806300f, -0.374100f, 0.458300f},
	{-0.474700f, -0.420600f, 0.773200f},
	{-0.822800f, -0.505200f, 0.260500f},
	{-0.068400f, -0.464900f, 0.882700f},
	{-0.146900f, -0.974600f, 0.169200f},
	{-0.682200f, -0.483700f, -0.548300f},
};

GLfloat bodyTexCoords[777][2] = {
	{0.898658f, 0.057073f},
	{0.889007f, 0.046779f},
	{0.907828f, 0.054864f},
	{0.885144f, 0.041628f},
	{0.869599f, 0.021262f},
	{0.855696f, 0.029732f},
	{0.855708f, 0.019633f},
	{0.886403f, 0.024718f},
	{0.869672f, 0.030820f},
	{0.902863f, 0.029253f},
	{0.887383f, 0.034982f},
	{0.917595f, 0.033740f},
	{0.904527f, 0.041844f},
	{0.936238f, 0.038930f},
	{0.918646f, 0.047833f},
	{0.951871f, 0.055773f},
	{0.936149f, 0.053340f},
	{0.952433f, 0.040852f},
	{0.966959f, 0.056901f},
	{0.967865f, 0.041723f},
	{0.980903f, 0.058227f},
	{0.982319f, 0.044398f},
	{0.989259f, 0.059239f},
	{0.868340f, 0.038180f},
	{0.236349f, 0.392686f},
	{0.247376f, 0.417877f},
	{0.228688f, 0.411477f},
	{0.188186f, 0.379751f},
	{0.168289f, 0.396895f},
	{0.168330f, 0.379169f},
	{0.212468f, 0.384309f},
	{0.186134f, 0.397694f},
	{0.206577f, 0.403550f},
	{0.181910f, 0.418239f},
	{0.168178f, 0.445503f},
	{0.168246f, 0.415769f},
	{0.200354f, 0.423758f},
	{0.177727f, 0.446739f},
	{0.193813f, 0.449299f},
	{0.221667f, 0.430255f},
	{0.212885f, 0.456599f},
	{0.233778f, 0.460668f},
	{0.255848f, 0.461859f},
	{0.250905f, 0.437272f},
	{0.260101f, 0.438468f},
	{0.240678f, 0.435181f},
	{0.294703f, 0.313492f},
	{0.281226f, 0.358164f},
	{0.258554f, 0.333654f},
	{0.314614f, 0.307517f},
	{0.302908f, 0.343183f},
	{0.259779f, 0.484617f},
	{0.245267f, 0.461841f},
	{0.211926f, 0.482155f},
	{0.230844f, 0.482765f},
	{0.200376f, 0.472918f},
	{0.168138f, 0.462611f},
	{0.177720f, 0.462617f},
	{0.189618f, 0.464790f},
	{0.415943f, 0.468916f},
	{0.397536f, 0.472247f},
	{0.402940f, 0.458810f},
	{0.422856f, 0.454402f},
	{0.405097f, 0.442679f},
	{0.441942f, 0.435492f},
	{0.449938f, 0.458179f},
	{0.437149f, 0.454377f},
	{0.460186f, 0.440886f},
	{0.422637f, 0.430434f},
	{0.405069f, 0.422274f},
	{0.391017f, 0.413396f},
	{0.378274f, 0.423881f},
	{0.375866f, 0.404469f},
	{0.389974f, 0.392319f},
	{0.371506f, 0.383821f},
	{0.459854f, 0.416358f},
	{0.440923f, 0.412169f},
	{0.421842f, 0.408046f},
	{0.405035f, 0.400909f},
	{0.420564f, 0.386200f},
	{0.405789f, 0.381190f},
	{0.459478f, 0.388678f},
	{0.439666f, 0.387808f},
	{0.392339f, 0.341527f},
	{0.366556f, 0.362118f},
	{0.357785f, 0.338151f},
	{0.459040f, 0.356394f},
	{0.438219f, 0.358822f},
	{0.418242f, 0.361411f},
	{0.408392f, 0.366142f},
	{0.344288f, 0.260103f},
	{0.353953f, 0.292802f},
	{0.336152f, 0.288958f},
	{0.349408f, 0.308707f},
	{0.331612f, 0.314449f},
	{0.333255f, 0.303278f},
	{0.388286f, 0.262013f},
	{0.362422f, 0.261882f},
	{0.458217f, 0.295721f},
	{0.436303f, 0.264902f},
	{0.457845f, 0.268339f},
	{0.435664f, 0.293429f},
	{0.412968f, 0.262773f},
	{0.410918f, 0.293339f},
	{0.382594f, 0.294123f},
	{0.168805f, 0.171746f},
	{0.192978f, 0.151425f},
	{0.194192f, 0.182858f},
	{0.226771f, 0.162466f},
	{0.225933f, 0.195180f},
	{0.260973f, 0.167867f},
	{0.259926f, 0.200647f},
	{0.286448f, 0.201018f},
	{0.287717f, 0.169292f},
	{0.304535f, 0.200414f},
	{0.306339f, 0.170220f},
	{0.384078f, 0.160318f},
	{0.356482f, 0.135710f},
	{0.374692f, 0.131823f},
	{0.456316f, 0.155629f},
	{0.439193f, 0.122540f},
	{0.455837f, 0.120293f},
	{0.440739f, 0.156026f},
	{0.420142f, 0.124699f},
	{0.422163f, 0.156612f},
	{0.398603f, 0.128091f},
	{0.405314f, 0.158305f},
	{0.168984f, 0.093921f},
	{0.182225f, 0.075778f},
	{0.191418f, 0.096146f},
	{0.169058f, 0.061443f},
	{0.169022f, 0.077288f},
	{0.169094f, 0.045957f},
	{0.179328f, 0.059396f},
	{0.454408f, 0.014940f},
	{0.445188f, 0.001213f},
	{0.454220f, 0.001042f},
	{0.454580f, 0.027597f},
	{0.442945f, 0.036952f},
	{0.444848f, 0.024569f},
	{0.444827f, 0.013955f},
	{0.454915f, 0.052317f},
	{0.454723f, 0.038161f},
	{0.438059f, 0.054598f},
	{0.428456f, 0.042862f},
	{0.413271f, 0.058926f},
	{0.391976f, 0.052788f},
	{0.411114f, 0.046595f},
	{0.394319f, 0.062683f},
	{0.374090f, 0.061820f},
	{0.457183f, 0.219532f},
	{0.436752f, 0.236535f},
	{0.437317f, 0.213218f},
	{0.415819f, 0.233759f},
	{0.418201f, 0.209360f},
	{0.399175f, 0.209507f},
	{0.394255f, 0.232811f},
	{0.378566f, 0.210052f},
	{0.371839f, 0.232630f},
	{0.362267f, 0.208214f},
	{0.356104f, 0.230317f},
	{0.287695f, 0.252998f},
	{0.310179f, 0.275125f},
	{0.290640f, 0.277413f},
	{0.259723f, 0.255269f},
	{0.260861f, 0.281685f},
	{0.224558f, 0.263735f},
	{0.222665f, 0.295572f},
	{0.193187f, 0.268919f},
	{0.192733f, 0.307802f},
	{0.168583f, 0.268872f},
	{0.168484f, 0.311984f},
	{0.193402f, 0.224944f},
	{0.168695f, 0.220063f},
	{0.225961f, 0.229056f},
	{0.259496f, 0.229939f},
	{0.286334f, 0.229078f},
	{0.305610f, 0.251051f},
	{0.366993f, 0.188227f},
	{0.383875f, 0.188281f},
	{0.403289f, 0.186132f},
	{0.438755f, 0.187576f},
	{0.420196f, 0.185101f},
	{0.456833f, 0.193693f},
	{0.304917f, 0.228060f},
	{0.364182f, 0.163877f},
	{0.292311f, 0.366618f},
	{0.289494f, 0.382133f},
	{0.281685f, 0.377101f},
	{0.280440f, 0.394300f},
	{0.273056f, 0.408448f},
	{0.272803f, 0.389368f},
	{0.266449f, 0.423178f},
	{0.264397f, 0.404999f},
	{0.257277f, 0.420992f},
	{0.371348f, 0.456811f},
	{0.389073f, 0.448854f},
	{0.382081f, 0.466462f},
	{0.376115f, 0.440012f},
	{0.391455f, 0.433086f},
	{0.390336f, 0.371030f},
	{0.323670f, 0.351830f},
	{0.313323f, 0.365880f},
	{0.308080f, 0.356832f},
	{0.300650f, 0.372733f},
	{0.458558f, 0.320894f},
	{0.436017f, 0.322741f},
	{0.411459f, 0.325512f},
	{0.320364f, 0.337361f},
	{0.255236f, 0.400866f},
	{0.245483f, 0.486616f},
	{0.853607f, 0.641023f},
	{0.827519f, 0.650887f},
	{0.830153f, 0.632063f},
	{0.872342f, 0.659383f},
	{0.849816f, 0.656571f},
	{0.882196f, 0.672313f},
	{0.868478f, 0.669883f},
	{0.890486f, 0.684893f},
	{0.878713f, 0.679920f},
	{0.898953f, 0.696227f},
	{0.887764f, 0.690794f},
	{0.906735f, 0.706559f},
	{0.896496f, 0.700959f},
	{0.904868f, 0.710554f},
	{0.915370f, 0.715843f},
	{0.914342f, 0.719254f},
	{0.928375f, 0.722426f},
	{0.941366f, 0.728402f},
	{0.927131f, 0.725734f},
	{0.718407f, 0.724086f},
	{0.706285f, 0.734943f},
	{0.704324f, 0.732159f},
	{0.735515f, 0.719540f},
	{0.720230f, 0.727797f},
	{0.751290f, 0.705576f},
	{0.734937f, 0.715039f},
	{0.751884f, 0.697645f},
	{0.764704f, 0.691603f},
	{0.764320f, 0.681401f},
	{0.778748f, 0.677192f},
	{0.778374f, 0.663773f},
	{0.793837f, 0.664284f},
	{0.793818f, 0.648120f},
	{0.810276f, 0.655639f},
	{0.811158f, 0.637938f},
	{0.285458f, 0.982157f},
	{0.265259f, 0.978564f},
	{0.283623f, 0.973574f},
	{0.303403f, 0.976813f},
	{0.301456f, 0.967475f},
	{0.321493f, 0.969373f},
	{0.319207f, 0.959797f},
	{0.175640f, 0.995932f},
	{0.186524f, 0.987430f},
	{0.191330f, 0.995290f},
	{0.207751f, 0.986511f},
	{0.209826f, 0.994734f},
	{0.227137f, 0.985564f},
	{0.228820f, 0.993815f},
	{0.247841f, 0.990586f},
	{0.246141f, 0.982440f},
	{0.266923f, 0.986684f},
	{0.125565f, 0.974205f},
	{0.141832f, 0.954830f},
	{0.141629f, 0.980730f},
	{0.087943f, 0.945620f},
	{0.097918f, 0.965018f},
	{0.086453f, 0.964932f},
	{0.074910f, 0.945402f},
	{0.073719f, 0.968967f},
	{0.057412f, 0.965521f},
	{0.049350f, 0.937730f},
	{0.040391f, 0.960700f},
	{0.029220f, 0.934329f},
	{0.021304f, 0.955760f},
	{0.010074f, 0.931681f},
	{0.001690f, 0.952445f},
	{0.296028f, 0.944051f},
	{0.278980f, 0.949663f},
	{0.261091f, 0.953820f},
	{0.241665f, 0.957750f},
	{0.221806f, 0.960523f},
	{0.201478f, 0.961916f},
	{0.161955f, 0.989583f},
	{0.181203f, 0.962362f},
	{0.159813f, 0.959932f},
	{0.407307f, 0.482268f},
	{0.387472f, 0.480303f},
	{0.869195f, 0.013898f},
	{0.855715f, 0.013009f},
	{0.885095f, 0.015518f},
	{0.901790f, 0.018186f},
	{0.917234f, 0.020500f},
	{0.936929f, 0.024254f},
	{0.954123f, 0.024649f},
	{0.965248f, 0.022529f},
	{0.975872f, 0.025091f},
	{0.994373f, 0.034746f},
	{0.985759f, 0.029656f},
	{0.867967f, 0.006260f},
	{0.855723f, 0.006188f},
	{0.883362f, 0.006198f},
	{0.900128f, 0.008509f},
	{0.937914f, 0.014313f},
	{0.917438f, 0.008566f},
	{0.954381f, 0.012497f},
	{0.980102f, 0.009103f},
	{0.967298f, 0.003152f},
	{0.989549f, 0.018207f},
	{0.998472f, 0.024042f},
	{0.841813f, 0.021230f},
	{0.841718f, 0.030787f},
	{0.825001f, 0.024645f},
	{0.823998f, 0.034908f},
	{0.808530f, 0.029142f},
	{0.806837f, 0.041729f},
	{0.793788f, 0.033594f},
	{0.792705f, 0.047684f},
	{0.775133f, 0.038741f},
	{0.775188f, 0.053150f},
	{0.759461f, 0.055547f},
	{0.758933f, 0.040624f},
	{0.744370f, 0.056639f},
	{0.743499f, 0.041460f},
	{0.730423f, 0.057933f},
	{0.729039f, 0.044101f},
	{0.722065f, 0.058926f},
	{0.720377f, 0.046886f},
	{0.603755f, 0.914740f},
	{0.587229f, 0.931806f},
	{0.589112f, 0.913891f},
	{0.572449f, 0.925308f},
	{0.573726f, 0.910689f},
	{0.558053f, 0.917660f},
	{0.559186f, 0.904706f},
	{0.543230f, 0.909855f},
	{0.544779f, 0.898180f},
	{0.529236f, 0.901778f},
	{0.531310f, 0.890702f},
	{0.515765f, 0.894628f},
	{0.517878f, 0.883924f},
	{0.502572f, 0.888760f},
	{0.504670f, 0.878526f},
	{0.708355f, 0.888728f},
	{0.729632f, 0.891658f},
	{0.710699f, 0.899138f},
	{0.691042f, 0.896914f},
	{0.693386f, 0.908617f},
	{0.676144f, 0.904705f},
	{0.678986f, 0.918889f},
	{0.661490f, 0.910581f},
	{0.664325f, 0.927191f},
	{0.651311f, 0.913167f},
	{0.653636f, 0.931924f},
	{0.616261f, 0.936781f},
	{0.601971f, 0.935983f},
	{0.617006f, 0.914371f},
	{0.636138f, 0.935828f},
	{0.635113f, 0.914600f},
	{0.543014f, 0.917516f},
	{0.527969f, 0.912271f},
	{0.528571f, 0.907475f},
	{0.695010f, 0.916813f},
	{0.706523f, 0.912750f},
	{0.696908f, 0.921350f},
	{0.089106f, 0.417514f},
	{0.100249f, 0.392374f},
	{0.107824f, 0.411200f},
	{0.148471f, 0.379660f},
	{0.150441f, 0.397612f},
	{0.124168f, 0.384106f},
	{0.129971f, 0.403374f},
	{0.154571f, 0.418176f},
	{0.158623f, 0.446695f},
	{0.136101f, 0.423610f},
	{0.142525f, 0.449182f},
	{0.114759f, 0.430009f},
	{0.123419f, 0.456394f},
	{0.102509f, 0.460366f},
	{0.095725f, 0.434848f},
	{0.028683f, 0.356191f},
	{0.036040f, 0.372126f},
	{0.023399f, 0.365214f},
	{0.013116f, 0.351118f},
	{0.008798f, 0.361634f},
	{0.055514f, 0.357613f},
	{0.042259f, 0.312913f},
	{0.078308f, 0.333224f},
	{0.033918f, 0.342566f},
	{0.022375f, 0.306847f},
	{0.124261f, 0.481954f},
	{0.105341f, 0.482477f},
	{0.135854f, 0.472770f},
	{0.158556f, 0.462573f},
	{0.146649f, 0.464691f},
	{0.523664f, 0.470536f},
	{0.505174f, 0.467705f},
	{0.517897f, 0.457250f},
	{0.497869f, 0.453385f},
	{0.515304f, 0.441184f},
	{0.478278f, 0.434999f},
	{0.483581f, 0.453747f},
	{0.470900f, 0.457895f},
	{0.460447f, 0.460133f},
	{0.497438f, 0.429419f},
	{0.514778f, 0.420785f},
	{0.478663f, 0.411658f},
	{0.497625f, 0.407018f},
	{0.514233f, 0.399427f},
	{0.498311f, 0.385146f},
	{0.512943f, 0.379736f},
	{0.479259f, 0.387270f},
	{0.479919f, 0.358256f},
	{0.499959f, 0.360303f},
	{0.509933f, 0.364764f},
	{0.562363f, 0.289975f},
	{0.571138f, 0.257026f},
	{0.580053f, 0.285649f},
	{0.570965f, 0.304421f},
	{0.585283f, 0.311007f},
	{0.571974f, 0.319774f},
	{0.532584f, 0.337443f},
	{0.559492f, 0.335600f},
	{0.527208f, 0.260128f},
	{0.553059f, 0.259296f},
	{0.479287f, 0.264319f},
	{0.480699f, 0.292818f},
	{0.502555f, 0.261558f},
	{0.505434f, 0.292057f},
	{0.144727f, 0.151314f},
	{0.168873f, 0.142365f},
	{0.143368f, 0.182741f},
	{0.110883f, 0.162200f},
	{0.111571f, 0.194918f},
	{0.076656f, 0.167445f},
	{0.051030f, 0.200478f},
	{0.077553f, 0.200229f},
	{0.032945f, 0.199791f},
	{0.049906f, 0.168746f},
	{0.528656f, 0.158357f},
	{0.555574f, 0.133010f},
	{0.548641f, 0.161375f},
	{0.472536f, 0.122087f},
	{0.471899f, 0.155603f},
	{0.491639f, 0.123729f},
	{0.490484f, 0.155685f},
	{0.513262f, 0.126536f},
	{0.507373f, 0.156920f},
	{0.537265f, 0.129618f},
	{0.155826f, 0.075718f},
	{0.146540f, 0.096043f},
	{0.158799f, 0.059349f},
	{0.463252f, 0.000968f},
	{0.466464f, 0.036633f},
	{0.464226f, 0.024306f},
	{0.471827f, 0.054140f},
	{0.481108f, 0.042148f},
	{0.496723f, 0.057794f},
	{0.498545f, 0.045409f},
	{0.517844f, 0.051080f},
	{0.515770f, 0.061036f},
	{0.535968f, 0.059624f},
	{0.533853f, 0.069290f},
	{0.478068f, 0.235975f},
	{0.457465f, 0.240276f},
	{0.476871f, 0.212682f},
	{0.498919f, 0.232632f},
	{0.514899f, 0.207937f},
	{0.495875f, 0.208306f},
	{0.535515f, 0.207923f},
	{0.520449f, 0.231100f},
	{0.551758f, 0.205643f},
	{0.542852f, 0.230310f},
	{0.049544f, 0.252452f},
	{0.026959f, 0.274476f},
	{0.031638f, 0.250423f},
	{0.077506f, 0.254851f},
	{0.046487f, 0.276853f},
	{0.112631f, 0.263478f},
	{0.076247f, 0.281262f},
	{0.143978f, 0.268806f},
	{0.114378f, 0.295324f},
	{0.144254f, 0.307691f},
	{0.143965f, 0.224831f},
	{0.111388f, 0.228793f},
	{0.077848f, 0.229523f},
	{0.051016f, 0.228538f},
	{0.032437f, 0.227435f},
	{0.546491f, 0.185793f},
	{0.529617f, 0.186305f},
	{0.510152f, 0.184682f},
	{0.493224f, 0.184110f},
	{0.474739f, 0.187088f},
	{0.063470f, 0.407967f},
	{0.063808f, 0.388886f},
	{0.072145f, 0.404558f},
	{0.070009f, 0.422728f},
	{0.079192f, 0.420584f},
	{0.076287f, 0.438047f},
	{0.085489f, 0.436892f},
	{0.080433f, 0.461456f},
	{0.091013f, 0.461487f},
	{0.549424f, 0.454396f},
	{0.531490f, 0.446922f},
	{0.544203f, 0.437731f},
	{0.528680f, 0.431224f},
	{0.541607f, 0.421665f},
	{0.528584f, 0.411530f},
	{0.543488f, 0.402196f},
	{0.529055f, 0.390432f},
	{0.547285f, 0.381436f},
	{0.528116f, 0.369161f},
	{0.551645f, 0.359607f},
	{0.481141f, 0.322129f},
	{0.016489f, 0.336665f},
	{0.044476f, 0.366114f},
	{0.081325f, 0.400467f},
	{0.505765f, 0.324233f},
	{0.537236f, 0.501190f},
	{0.517038f, 0.504783f},
	{0.518701f, 0.496663f},
	{0.555182f, 0.506534f},
	{0.535401f, 0.509772f},
	{0.573272f, 0.513974f},
	{0.553234f, 0.515872f},
	{0.427419f, 0.487414f},
	{0.438303f, 0.495917f},
	{0.413734f, 0.493764f},
	{0.443109f, 0.488057f},
	{0.459530f, 0.496836f},
	{0.461605f, 0.488613f},
	{0.478916f, 0.497783f},
	{0.499619f, 0.492761f},
	{0.480599f, 0.489532f},
	{0.497919f, 0.500907f},
	{0.393611f, 0.528517f},
	{0.377343f, 0.509142f},
	{0.393408f, 0.502617f},
	{0.349697f, 0.518329f},
	{0.339722f, 0.537727f},
	{0.338232f, 0.518415f},
	{0.326689f, 0.537944f},
	{0.325498f, 0.514380f},
	{0.309191f, 0.517825f},
	{0.301129f, 0.545617f},
	{0.292170f, 0.522647f},
	{0.280999f, 0.549017f},
	{0.273083f, 0.527587f},
	{0.261852f, 0.551665f},
	{0.253469f, 0.530901f},
	{0.570986f, 0.523550f},
	{0.547806f, 0.539296f},
	{0.530759f, 0.533684f},
	{0.512870f, 0.529526f},
	{0.493443f, 0.525597f},
	{0.473585f, 0.522824f},
	{0.453256f, 0.521431f},
	{0.432981f, 0.520985f},
	{0.411592f, 0.523414f},
	{0.533943f, 0.478316f},
	{0.514169f, 0.480819f},
	{0.538957f, 0.464334f},
	{0.842234f, 0.013866f},
	{0.826330f, 0.015449f},
	{0.809629f, 0.018077f},
	{0.794180f, 0.020356f},
	{0.774476f, 0.024063f},
	{0.757280f, 0.024418f},
	{0.746161f, 0.022271f},
	{0.735531f, 0.024809f},
	{0.725633f, 0.029352f},
	{0.717007f, 0.034421f},
	{0.843479f, 0.006231f},
	{0.828083f, 0.006133f},
	{0.811312f, 0.008405f},
	{0.794003f, 0.008421f},
	{0.773514f, 0.014120f},
	{0.757050f, 0.012265f},
	{0.744155f, 0.002890f},
	{0.731337f, 0.008812f},
	{0.721869f, 0.017894f},
	{0.712933f, 0.023709f},
	{0.825302f, 0.719779f},
	{0.843781f, 0.696755f},
	{0.842756f, 0.719667f},
	{0.812221f, 0.719800f},
	{0.823905f, 0.695802f},
	{0.794872f, 0.700778f},
	{0.809614f, 0.696600f},
	{0.797409f, 0.720952f},
	{0.780093f, 0.707275f},
	{0.782071f, 0.724365f},
	{0.765697f, 0.714924f},
	{0.767413f, 0.730020f},
	{0.750873f, 0.722728f},
	{0.752984f, 0.736476f},
	{0.736879f, 0.730805f},
	{0.739422f, 0.743972f},
	{0.723409f, 0.737955f},
	{0.725911f, 0.750730f},
	{0.710216f, 0.743824f},
	{0.915532f, 0.745675f},
	{0.937275f, 0.740926f},
	{0.934543f, 0.752520f},
	{0.898198f, 0.737491f},
	{0.918343f, 0.733446f},
	{0.883355f, 0.729668f},
	{0.901030f, 0.723966f},
	{0.868754f, 0.723652f},
	{0.886629f, 0.713694f},
	{0.858550f, 0.721028f},
	{0.871968f, 0.705392f},
	{0.861279f, 0.700659f},
	{0.670477f, 0.951370f},
	{0.656316f, 0.949400f},
	{0.666973f, 0.942738f},
	{0.660178f, 0.960914f},
	{0.637833f, 0.956809f},
	{0.619427f, 0.978495f},
	{0.616912f, 0.958785f},
	{0.602483f, 0.973935f},
	{0.601691f, 0.955516f},
	{0.586197f, 0.965551f},
	{0.586308f, 0.948815f},
	{0.571168f, 0.953111f},
	{0.571601f, 0.939236f},
	{0.557126f, 0.939246f},
	{0.557535f, 0.928657f},
	{0.543546f, 0.925659f},
	{0.512896f, 0.904156f},
	{0.514698f, 0.900152f},
	{0.500960f, 0.894048f},
	{0.732337f, 0.900435f},
	{0.718001f, 0.902585f},
	{0.731090f, 0.896929f},
	{0.719276f, 0.906287f},
	{0.705476f, 0.908882f},
	{0.685929f, 0.925467f},
	{0.688435f, 0.930820f},
	{0.676864f, 0.934073f},
	{0.679658f, 0.940786f},
	{0.047153f, 0.381578f},
	{0.054974f, 0.376573f},
	{0.085041f, 0.354072f},
	{0.063684f, 0.369252f},
	{0.115373f, 0.345296f},
	{0.145211f, 0.331628f},
	{0.145027f, 0.345638f},
	{0.168420f, 0.339619f},
	{0.168395f, 0.350901f},
	{0.191783f, 0.345687f},
	{0.191659f, 0.331612f},
	{0.221441f, 0.345533f},
	{0.223335f, 0.326353f},
	{0.251727f, 0.354466f},
	{0.273161f, 0.369917f},
	{0.264442f, 0.383473f},
	{0.244976f, 0.371777f},
	{0.217884f, 0.363125f},
	{0.190287f, 0.361006f},
	{0.146455f, 0.360899f},
	{0.118849f, 0.362898f},
	{0.072201f, 0.383031f},
	{0.091719f, 0.371427f},
	{0.056151f, 0.393786f},
	{0.168366f, 0.363275f},
	{0.113567f, 0.326114f},
	{0.558518f, 0.227572f},
	{0.455287f, 0.079735f},
	{0.438154f, 0.081576f},
	{0.472464f, 0.081110f},
	{0.494118f, 0.082955f},
	{0.520452f, 0.088321f},
	{0.546226f, 0.095949f},
	{0.567955f, 0.082593f},
	{0.551013f, 0.076901f},
	{0.048794f, 0.117927f},
	{0.030632f, 0.135605f},
	{0.030612f, 0.117126f},
	{0.067275f, 0.117989f},
	{0.048904f, 0.135434f},
	{0.085406f, 0.133484f},
	{0.067315f, 0.134972f},
	{0.085490f, 0.117028f},
	{0.103029f, 0.130497f},
	{0.103339f, 0.114908f},
	{0.120103f, 0.127014f},
	{0.120880f, 0.111624f},
	{0.136449f, 0.123118f},
	{0.136058f, 0.107265f},
	{0.152252f, 0.119043f},
	{0.185600f, 0.119120f},
	{0.168928f, 0.118098f},
	{0.201848f, 0.107416f},
	{0.217006f, 0.111844f},
	{0.201384f, 0.123267f},
	{0.234532f, 0.115209f},
	{0.217712f, 0.127238f},
	{0.252370f, 0.117411f},
	{0.234770f, 0.130799f},
	{0.270581f, 0.118456f},
	{0.252379f, 0.133867f},
	{0.288872f, 0.135984f},
	{0.270463f, 0.135438f},
	{0.289063f, 0.118478f},
	{0.307143f, 0.136239f},
	{0.342739f, 0.085648f},
	{0.364822f, 0.098409f},
	{0.347768f, 0.103404f},
	{0.376467f, 0.071425f},
	{0.359520f, 0.079498f},
	{0.390379f, 0.090086f},
	{0.416558f, 0.084007f},
	{0.563408f, 0.100479f},
	{0.031280f, 0.169590f},
	{0.076397f, 0.484197f},
	{0.750679f, 0.715823f},
	{0.736280f, 0.725670f},
	{0.722447f, 0.732976f},
	{0.708762f, 0.739057f},
	{0.940182f, 0.731604f},
	{0.925529f, 0.730614f},
	{0.913030f, 0.724386f},
	{0.902493f, 0.716578f},
	{0.893355f, 0.708055f},
	{0.884250f, 0.699718f},
	{0.874355f, 0.691378f},
	{0.863695f, 0.684907f},
	{0.845309f, 0.677843f},
	{0.824491f, 0.675968f},
	{0.809362f, 0.678993f},
	{0.794042f, 0.685445f},
	{0.779328f, 0.694721f},
	{0.765230f, 0.705011f},
	{0.707727f, 0.916741f},
	{0.699091f, 0.926025f},
	{0.691309f, 0.936357f},
	{0.682843f, 0.947690f},
	{0.674552f, 0.960271f},
	{0.664699f, 0.973200f},
	{0.641528f, 0.973369f},
	{0.645963f, 0.991560f},
	{0.622510f, 1.000520f},
	{0.603514f, 0.994646f},
	{0.586174f, 0.984464f},
	{0.570730f, 0.968811f},
	{0.556677f, 0.951183f},
	{0.544241f, 0.934938f},
	{0.527296f, 0.917587f},
	{0.510763f, 0.908498f},
	{0.498975f, 0.897167f},
	{0.496681f, 0.900425f},
	{0.733723f, 0.904181f},
	{0.720732f, 0.910157f},
	{0.533769f, 0.292073f},
	{0.567395f, 0.305723f},
	{0.990974f, 0.047203f},
	{0.345154f, 0.322851f},
	{0.178342f, 0.044953f},
	{0.327940f, 0.362366f},
	{0.063934f, 0.942231f},
	{0.314108f, 0.936958f},
	{0.396207f, 0.496597f},
	{0.803506f, 0.054741f},
	{0.843034f, 0.038150f},
	{0.727195f, 0.881936f},
	{0.583338f, 0.299886f},
	{0.159851f, 0.044911f},
	{0.463959f, 0.013696f},
	{0.090684f, 0.486261f},
	{0.315713f, 0.541116f},
	{0.565886f, 0.546389f},
	{0.525654f, 0.494841f},
	{0.712641f, 0.756068f},
	{0.307248f, 0.117761f},
	{0.938590f, 0.736174f},
};

GLuint bodyIndices[1185][3][3] = {
	{{39, 0, 0}, {41, 1, 1}, {40, 2, 2}},
	{{51, 3, 3}, {40, 2, 2}, {41, 1, 1}},
	{{52, 4, 4}, {0, 5, 5}, {2, 6, 6}},
	{{53, 7, 7}, {42, 8, 8}, {52, 4, 4}},
	{{54, 9, 9}, {44, 10, 10}, {53, 7, 7}},
	{{55, 11, 11}, {43, 12, 12}, {54, 9, 9}},
	{{56, 13, 13}, {46, 14, 14}, {55, 11, 11}},
	{{56, 13, 13}, {49, 15, 15}, {45, 16, 16}},
	{{249, 17, 17}, {48, 18, 18}, {49, 15, 15}},
	{{57, 19, 19}, {47, 20, 20}, {48, 18, 18}},
	{{58, 21, 21}, {1, 22, 22}, {47, 20, 20}},
	{{50, 23, 23}, {0, 5, 5}, {42, 8, 8}},
	{{43, 12, 12}, {51, 3, 3}, {44, 10, 10}},
	{{104, 24, 24}, {107, 25, 25}, {108, 26, 26}},
	{{105, 27, 27}, {8, 28, 28}, {7, 29, 29}},
	{{106, 30, 30}, {110, 31, 31}, {105, 27, 27}},
	{{111, 32, 32}, {104, 24, 24}, {108, 26, 26}},
	{{113, 33, 33}, {10, 34, 34}, {9, 35, 35}},
	{{114, 36, 36}, {112, 37, 37}, {113, 33, 33}},
	{{115, 38, 38}, {116, 39, 39}, {117, 40, 40}},
	{{116, 39, 39}, {121, 41, 41}, {117, 40, 40}},
	{{86, 42, 42}, {119, 43, 43}, {82, 44, 44}},
	{{114, 36, 36}, {108, 26, 26}, {116, 39, 39}},
	{{108, 26, 26}, {118, 45, 45}, {116, 39, 39}},
	{{9, 35, 35}, {110, 31, 31}, {113, 33, 33}},
	{{113, 33, 33}, {111, 32, 32}, {114, 36, 36}},
	{{126, 46, 46}, {491, 47, 47}, {100, 48, 48}},
	{{127, 49, 49}, {122, 50, 50}, {126, 46, 46}},
	{{85, 51, 51}, {120, 52, 52}, {86, 42, 42}},
	{{62, 53, 53}, {121, 41, 41}, {134, 54, 54}},
	{{117, 40, 40}, {62, 53, 53}, {61, 55, 55}},
	{{4, 56, 56}, {112, 37, 37}, {59, 57, 57}},
	{{115, 38, 38}, {59, 57, 57}, {112, 37, 37}},
	{{117, 40, 40}, {60, 58, 58}, {115, 38, 38}},
	{{64, 59, 59}, {248, 60, 60}, {232, 61, 61}},
	{{65, 62, 62}, {232, 61, 61}, {233, 63, 63}},
	{{138, 64, 64}, {67, 65, 65}, {66, 66, 66}},
	{{13, 67, 67}, {67, 65, 65}, {138, 64, 64}},
	{{138, 64, 64}, {65, 62, 62}, {137, 68, 68}},
	{{137, 68, 68}, {233, 63, 63}, {234, 69, 69}},
	{{139, 70, 70}, {69, 71, 71}, {70, 72, 72}},
	{{140, 73, 73}, {70, 72, 72}, {71, 74, 74}},
	{{138, 64, 64}, {14, 75, 75}, {13, 67, 67}},
	{{137, 68, 68}, {141, 76, 76}, {138, 64, 64}},
	{{142, 77, 77}, {234, 69, 69}, {235, 78, 78}},
	{{144, 79, 79}, {235, 78, 78}, {236, 80, 80}},
	{{15, 81, 81}, {141, 76, 76}, {145, 82, 82}},
	{{145, 82, 82}, {142, 77, 77}, {144, 79, 79}},
	{{146, 83, 83}, {72, 84, 84}, {73, 85, 85}},
	{{36, 86, 86}, {145, 82, 82}, {239, 87, 87}},
	{{239, 87, 87}, {144, 79, 79}, {238, 88, 88}},
	{{144, 79, 79}, {237, 89, 89}, {238, 88, 88}},
	{{127, 90, 49}, {151, 91, 90}, {124, 92, 91}},
	{{152, 93, 92}, {75, 94, 93}, {125, 95, 94}},
	{{153, 96, 95}, {151, 91, 90}, {150, 97, 96}},
	{{17, 98, 97}, {157, 99, 98}, {513, 100, 99}},
	{{155, 101, 100}, {158, 102, 101}, {157, 99, 98}},
	{{153, 96, 95}, {156, 103, 102}, {154, 104, 103}},
	{{11, 105, 104}, {162, 106, 105}, {129, 107, 106}},
	{{129, 107, 106}, {163, 108, 107}, {130, 109, 108}},
	{{130, 109, 108}, {164, 110, 109}, {128, 111, 110}},
	{{132, 112, 111}, {164, 110, 109}, {165, 113, 112}},
	{{131, 114, 113}, {165, 113, 112}, {166, 115, 114}},
	{{149, 116, 115}, {166, 117, 114}, {167, 118, 116}},
	{{18, 119, 117}, {168, 120, 118}, {20, 121, 119}},
	{{161, 122, 120}, {169, 123, 121}, {168, 120, 118}},
	{{160, 124, 122}, {170, 125, 123}, {169, 123, 121}},
	{{159, 126, 124}, {167, 118, 116}, {170, 125, 123}},
	{{21, 127, 125}, {174, 128, 126}, {171, 129, 127}},
	{{24, 130, 128}, {174, 128, 126}, {23, 131, 129}},
	{{25, 132, 130}, {175, 133, 131}, {24, 130, 128}},
	{{26, 134, 132}, {176, 135, 133}, {25, 136, 130}},
	{{28, 137, 134}, {178, 138, 135}, {180, 139, 136}},
	{{26, 134, 132}, {180, 139, 136}, {177, 140, 137}},
	{{29, 141, 138}, {178, 138, 135}, {27, 142, 139}},
	{{181, 143, 140}, {179, 144, 141}, {178, 138, 135}},
	{{184, 145, 142}, {179, 144, 141}, {181, 143, 140}},
	{{184, 145, 142}, {187, 146, 143}, {185, 147, 144}},
	{{186, 148, 145}, {240, 149, 146}, {187, 146, 143}},
	{{32, 150, 147}, {223, 151, 148}, {213, 152, 149}},
	{{213, 152, 149}, {224, 153, 150}, {214, 154, 151}},
	{{215, 155, 152}, {224, 153, 150}, {225, 156, 153}},
	{{216, 157, 154}, {225, 156, 153}, {226, 158, 155}},
	{{217, 159, 156}, {226, 158, 155}, {227, 160, 157}},
	{{218, 161, 158}, {227, 162, 157}, {228, 163, 159}},
	{{219, 164, 160}, {228, 163, 159}, {229, 165, 161}},
	{{220, 166, 162}, {229, 165, 161}, {230, 167, 163}},
	{{221, 168, 164}, {230, 167, 163}, {222, 169, 165}},
	{{33, 170, 166}, {222, 169, 165}, {35, 171, 167}},
	{{231, 172, 168}, {33, 170, 166}, {12, 173, 169}},
	{{205, 174, 170}, {221, 168, 164}, {231, 172, 168}},
	{{205, 174, 170}, {219, 164, 160}, {220, 166, 162}},
	{{206, 175, 171}, {218, 161, 158}, {219, 164, 160}},
	{{207, 176, 172}, {217, 177, 156}, {218, 161, 158}},
	{{208, 178, 173}, {216, 157, 154}, {217, 159, 156}},
	{{209, 179, 174}, {215, 155, 152}, {216, 157, 154}},
	{{210, 180, 175}, {214, 154, 151}, {215, 155, 152}},
	{{212, 181, 176}, {214, 154, 151}, {211, 182, 177}},
	{{31, 183, 178}, {213, 152, 149}, {212, 181, 176}},
	{{129, 107, 106}, {12, 173, 169}, {11, 105, 104}},
	{{130, 109, 108}, {231, 172, 168}, {129, 107, 106}},
	{{128, 111, 110}, {205, 174, 170}, {130, 109, 108}},
	{{128, 111, 110}, {207, 176, 172}, {206, 175, 171}},
	{{132, 112, 111}, {208, 184, 173}, {207, 176, 172}},
	{{131, 185, 113}, {209, 179, 174}, {208, 178, 173}},
	{{149, 116, 115}, {210, 180, 175}, {209, 179, 174}},
	{{159, 126, 124}, {211, 182, 177}, {210, 180, 175}},
	{{160, 124, 122}, {212, 181, 176}, {211, 182, 177}},
	{{18, 119, 117}, {212, 181, 176}, {161, 122, 120}},
	{{492, 186, 179}, {78, 187, 180}, {493, 188, 181}},
	{{79, 189, 182}, {493, 188, 181}, {78, 187, 180}},
	{{80, 190, 183}, {494, 191, 184}, {79, 189, 182}},
	{{81, 192, 185}, {102, 193, 186}, {80, 190, 183}},
	{{82, 44, 44}, {109, 194, 187}, {81, 192, 185}},
	{{85, 195, 51}, {135, 196, 188}, {133, 197, 189}},
	{{68, 198, 190}, {136, 199, 191}, {135, 196, 188}},
	{{71, 74, 74}, {143, 200, 192}, {140, 73, 73}},
	{{125, 201, 94}, {76, 202, 193}, {123, 203, 194}},
	{{123, 203, 194}, {77, 204, 195}, {492, 186, 179}},
	{{155, 101, 100}, {16, 205, 196}, {148, 206, 197}},
	{{156, 103, 102}, {148, 206, 197}, {147, 207, 198}},
	{{124, 92, 91}, {152, 93, 92}, {125, 95, 94}},
	{{124, 208, 91}, {123, 203, 194}, {122, 50, 50}},
	{{122, 50, 50}, {492, 186, 179}, {491, 47, 47}},
	{{103, 209, 199}, {109, 194, 187}, {107, 25, 25}},
	{{107, 25, 25}, {119, 43, 43}, {118, 45, 45}},
	{{118, 45, 45}, {120, 52, 52}, {121, 41, 41}},
	{{134, 54, 54}, {120, 52, 52}, {133, 210, 189}},
	{{233, 63, 63}, {135, 196, 188}, {136, 199, 191}},
	{{234, 69, 69}, {136, 199, 191}, {139, 70, 70}},
	{{235, 78, 78}, {139, 70, 70}, {140, 73, 73}},
	{{236, 80, 80}, {140, 73, 73}, {143, 200, 192}},
	{{237, 89, 89}, {143, 200, 192}, {146, 83, 83}},
	{{147, 207, 198}, {237, 89, 89}, {146, 83, 83}},
	{{238, 88, 88}, {148, 206, 197}, {239, 87, 87}},
	{{36, 86, 86}, {148, 206, 197}, {16, 205, 196}},
	{{86, 211, 42}, {562, 212, 200}, {85, 213, 51}},
	{{82, 214, 44}, {561, 215, 201}, {86, 211, 42}},
	{{81, 216, 185}, {560, 217, 202}, {82, 214, 44}},
	{{80, 218, 183}, {559, 219, 203}, {81, 216, 185}},
	{{79, 220, 182}, {558, 221, 204}, {80, 218, 183}},
	{{78, 222, 180}, {557, 223, 205}, {79, 220, 182}},
	{{556, 224, 206}, {77, 225, 195}, {555, 226, 207}},
	{{76, 227, 193}, {555, 226, 207}, {77, 225, 195}},
	{{75, 228, 93}, {554, 229, 208}, {76, 227, 193}},
	{{74, 230, 209}, {553, 231, 210}, {75, 232, 93}},
	{{74, 230, 209}, {551, 233, 211}, {552, 234, 212}},
	{{550, 235, 213}, {73, 236, 85}, {72, 237, 84}},
	{{72, 237, 84}, {566, 238, 214}, {550, 235, 213}},
	{{71, 239, 74}, {565, 240, 215}, {566, 238, 214}},
	{{70, 241, 72}, {564, 242, 216}, {565, 240, 215}},
	{{69, 243, 71}, {563, 244, 217}, {564, 242, 216}},
	{{68, 245, 190}, {562, 212, 200}, {563, 244, 217}},
	{{191, 246, 218}, {242, 247, 219}, {241, 248, 220}},
	{{190, 249, 221}, {241, 248, 220}, {243, 250, 222}},
	{{189, 251, 223}, {243, 250, 222}, {240, 252, 146}},
	{{197, 253, 224}, {244, 254, 225}, {196, 255, 226}},
	{{196, 255, 226}, {245, 256, 227}, {195, 257, 228}},
	{{195, 257, 228}, {246, 258, 229}, {194, 259, 230}},
	{{193, 260, 231}, {246, 258, 229}, {247, 261, 232}},
	{{192, 262, 233}, {247, 261, 232}, {242, 247, 219}},
	{{175, 263, 131}, {549, 264, 234}, {174, 265, 126}},
	{{548, 266, 235}, {177, 267, 137}, {180, 268, 136}},
	{{547, 269, 236}, {180, 268, 136}, {178, 270, 135}},
	{{179, 271, 141}, {547, 269, 236}, {178, 270, 135}},
	{{545, 272, 237}, {179, 271, 141}, {185, 273, 144}},
	{{544, 274, 238}, {185, 273, 144}, {187, 275, 143}},
	{{543, 276, 239}, {187, 275, 143}, {240, 277, 146}},
	{{542, 278, 240}, {240, 252, 146}, {243, 250, 222}},
	{{541, 279, 241}, {243, 250, 222}, {241, 248, 220}},
	{{540, 280, 242}, {241, 248, 220}, {242, 247, 219}},
	{{539, 281, 243}, {242, 247, 219}, {247, 261, 232}},
	{{246, 258, 229}, {539, 281, 243}, {247, 261, 232}},
	{{245, 256, 227}, {538, 282, 244}, {246, 258, 229}},
	{{244, 254, 225}, {537, 283, 245}, {245, 256, 227}},
	{{171, 284, 127}, {536, 285, 246}, {244, 254, 225}},
	{{174, 265, 126}, {535, 286, 247}, {171, 284, 127}},
	{{63, 287, 248}, {134, 288, 54}, {248, 60, 60}},
	{{133, 197, 189}, {232, 61, 61}, {248, 60, 60}},
	{{134, 288, 54}, {133, 197, 189}, {248, 60, 60}},
	{{250, 289, 249}, {2, 6, 6}, {37, 290, 250}},
	{{251, 291, 251}, {52, 4, 4}, {250, 289, 249}},
	{{252, 292, 252}, {53, 7, 7}, {251, 291, 251}},
	{{253, 293, 253}, {54, 9, 9}, {252, 292, 252}},
	{{254, 294, 254}, {55, 11, 11}, {253, 293, 253}},
	{{254, 294, 254}, {249, 17, 17}, {56, 13, 13}},
	{{255, 295, 255}, {57, 19, 19}, {249, 17, 17}},
	{{256, 296, 256}, {257, 297, 257}, {57, 19, 19}},
	{{257, 297, 257}, {58, 21, 21}, {57, 19, 19}},
	{{38, 298, 258}, {58, 21, 21}, {258, 299, 259}},
	{{59, 300, 57}, {37, 290, 250}, {4, 301, 56}},
	{{60, 302, 58}, {250, 289, 249}, {59, 300, 57}},
	{{61, 303, 55}, {251, 291, 251}, {60, 302, 58}},
	{{61, 303, 55}, {253, 293, 253}, {252, 292, 252}},
	{{63, 304, 248}, {253, 293, 253}, {62, 305, 53}},
	{{63, 304, 248}, {255, 295, 255}, {254, 294, 254}},
	{{64, 306, 59}, {256, 296, 256}, {255, 295, 255}},
	{{66, 307, 66}, {256, 296, 256}, {65, 308, 62}},
	{{67, 309, 65}, {257, 297, 257}, {66, 307, 66}},
	{{5, 310, 260}, {258, 299, 259}, {67, 309, 65}},
	{{269, 311, 261}, {0, 5, 5}, {260, 312, 262}},
	{{270, 313, 263}, {260, 312, 262}, {262, 314, 264}},
	{{271, 315, 265}, {262, 314, 264}, {261, 316, 266}},
	{{272, 317, 267}, {261, 316, 266}, {263, 318, 268}},
	{{273, 319, 269}, {263, 318, 268}, {267, 320, 270}},
	{{273, 319, 269}, {266, 321, 271}, {274, 322, 272}},
	{{274, 322, 272}, {265, 323, 273}, {275, 324, 274}},
	{{275, 324, 274}, {264, 325, 275}, {276, 326, 276}},
	{{276, 326, 276}, {1, 327, 22}, {3, 328, 277}},
	{{303, 329, 278}, {320, 330, 279}, {304, 331, 280}},
	{{304, 331, 280}, {321, 332, 281}, {305, 333, 282}},
	{{305, 333, 282}, {322, 334, 283}, {306, 335, 284}},
	{{306, 335, 284}, {323, 336, 285}, {307, 337, 286}},
	{{324, 338, 287}, {307, 337, 286}, {323, 336, 285}},
	{{308, 339, 288}, {325, 340, 289}, {309, 341, 290}},
	{{309, 341, 290}, {326, 342, 291}, {310, 343, 292}},
	{{311, 344, 293}, {326, 345, 291}, {327, 346, 294}},
	{{312, 347, 295}, {327, 346, 294}, {328, 348, 296}},
	{{313, 349, 297}, {328, 348, 296}, {329, 350, 298}},
	{{314, 351, 299}, {329, 350, 298}, {330, 352, 300}},
	{{315, 353, 301}, {330, 352, 300}, {331, 354, 302}},
	{{303, 329, 278}, {332, 355, 303}, {319, 356, 304}},
	{{318, 357, 305}, {302, 358, 306}, {332, 355, 303}},
	{{316, 359, 307}, {331, 354, 302}, {302, 358, 306}},
	{{613, 360, 308}, {597, 361, 309}, {612, 362, 310}},
	{{607, 363, 311}, {584, 364, 312}, {585, 365, 313}},
	{{341, 366, 314}, {338, 367, 315}, {345, 368, 316}},
	{{340, 369, 317}, {8, 28, 28}, {343, 370, 318}},
	{{339, 371, 319}, {343, 370, 318}, {344, 372, 320}},
	{{344, 372, 320}, {338, 367, 315}, {339, 371, 319}},
	{{346, 373, 321}, {10, 34, 34}, {351, 374, 322}},
	{{347, 375, 323}, {351, 374, 322}, {352, 376, 324}},
	{{348, 377, 325}, {352, 376, 324}, {353, 378, 326}},
	{{354, 379, 327}, {348, 377, 325}, {353, 378, 326}},
	{{345, 368, 316}, {347, 375, 323}, {348, 377, 325}},
	{{349, 380, 328}, {345, 368, 316}, {348, 377, 325}},
	{{9, 35, 35}, {343, 370, 318}, {8, 28, 28}},
	{{346, 373, 321}, {344, 372, 320}, {343, 370, 318}},
	{{357, 381, 329}, {295, 382, 330}, {294, 383, 331}},
	{{359, 384, 332}, {294, 383, 331}, {293, 385, 333}},
	{{487, 386, 334}, {519, 387, 335}, {488, 388, 336}},
	{{356, 389, 337}, {518, 390, 338}, {519, 387, 335}},
	{{354, 379, 327}, {280, 391, 339}, {368, 392, 340}},
	{{353, 378, 326}, {279, 393, 341}, {280, 391, 339}},
	{{4, 56, 56}, {351, 374, 322}, {10, 34, 34}},
	{{352, 376, 324}, {277, 394, 342}, {278, 395, 343}},
	{{353, 378, 326}, {278, 395, 343}, {279, 393, 341}},
	{{476, 396, 344}, {282, 397, 345}, {369, 398, 346}},
	{{369, 398, 346}, {283, 399, 347}, {371, 400, 348}},
	{{374, 401, 349}, {284, 402, 350}, {285, 403, 351}},
	{{13, 67, 67}, {285, 403, 351}, {5, 404, 260}},
	{{374, 401, 349}, {283, 399, 347}, {284, 402, 350}},
	{{371, 400, 348}, {373, 405, 352}, {375, 406, 353}},
	{{374, 401, 349}, {14, 75, 75}, {379, 407, 354}},
	{{373, 405, 352}, {379, 407, 354}, {380, 408, 355}},
	{{375, 406, 353}, {380, 408, 355}, {378, 409, 356}},
	{{378, 409, 356}, {383, 410, 357}, {382, 411, 358}},
	{{15, 81, 81}, {379, 407, 354}, {14, 75, 75}},
	{{384, 412, 359}, {380, 408, 355}, {379, 407, 354}},
	{{36, 86, 86}, {384, 412, 359}, {15, 81, 81}},
	{{387, 413, 360}, {383, 410, 357}, {384, 412, 359}},
	{{382, 411, 358}, {467, 414, 361}, {386, 415, 362}},
	{{391, 416, 363}, {518, 417, 338}, {358, 418, 364}},
	{{633, 419, 365}, {293, 420, 333}, {292, 421, 366}},
	{{385, 422, 367}, {292, 421, 366}, {291, 423, 368}},
	{{391, 416, 363}, {516, 424, 369}, {517, 425, 370}},
	{{17, 98, 97}, {514, 426, 371}, {395, 427, 372}},
	{{395, 427, 372}, {515, 428, 373}, {396, 429, 374}},
	{{516, 424, 369}, {396, 429, 374}, {515, 428, 373}},
	{{11, 105, 104}, {399, 430, 375}, {19, 431, 376}},
	{{361, 432, 377}, {400, 433, 378}, {399, 430, 375}},
	{{362, 434, 379}, {401, 435, 380}, {400, 433, 378}},
	{{364, 436, 381}, {401, 435, 380}, {360, 437, 382}},
	{{363, 438, 383}, {402, 439, 384}, {364, 436, 381}},
	{{390, 440, 385}, {403, 441, 386}, {363, 442, 383}},
	{{18, 119, 117}, {405, 443, 387}, {398, 444, 388}},
	{{398, 444, 388}, {419, 445, 389}, {397, 446, 390}},
	{{397, 446, 390}, {406, 447, 391}, {394, 448, 392}},
	{{390, 440, 385}, {406, 447, 391}, {404, 449, 393}},
	{{410, 450, 394}, {21, 127, 125}, {407, 451, 395}},
	{{410, 450, 394}, {24, 130, 128}, {23, 131, 129}},
	{{411, 452, 396}, {25, 132, 130}, {24, 130, 128}},
	{{412, 453, 397}, {26, 134, 132}, {25, 136, 130}},
	{{414, 454, 398}, {28, 137, 134}, {416, 455, 399}},
	{{26, 134, 132}, {416, 455, 399}, {28, 137, 134}},
	{{29, 141, 138}, {414, 454, 398}, {418, 456, 400}},
	{{418, 456, 400}, {414, 454, 398}, {415, 457, 401}},
	{{421, 458, 402}, {415, 457, 401}, {422, 459, 403}},
	{{421, 458, 402}, {424, 460, 404}, {423, 461, 405}},
	{{423, 461, 405}, {468, 462, 406}, {425, 463, 407}},
	{{32, 150, 147}, {459, 464, 408}, {34, 465, 409}},
	{{450, 466, 410}, {460, 467, 411}, {459, 464, 408}},
	{{452, 468, 412}, {460, 467, 411}, {451, 469, 413}},
	{{453, 470, 414}, {461, 471, 415}, {452, 468, 412}},
	{{454, 472, 416}, {462, 473, 417}, {453, 470, 414}},
	{{455, 474, 418}, {463, 475, 419}, {454, 476, 416}},
	{{456, 477, 420}, {464, 478, 421}, {455, 474, 418}},
	{{457, 479, 422}, {465, 480, 423}, {456, 477, 420}},
	{{458, 481, 424}, {365, 482, 425}, {457, 479, 422}},
	{{33, 170, 166}, {466, 483, 426}, {458, 481, 424}},
	{{366, 484, 427}, {33, 170, 166}, {458, 481, 424}},
	{{442, 485, 428}, {458, 481, 424}, {457, 479, 422}},
	{{442, 485, 428}, {456, 477, 420}, {443, 486, 429}},
	{{443, 486, 429}, {455, 474, 418}, {444, 487, 430}},
	{{444, 487, 430}, {454, 476, 416}, {445, 488, 431}},
	{{445, 489, 431}, {453, 470, 414}, {446, 490, 432}},
	{{446, 490, 432}, {452, 468, 412}, {447, 491, 433}},
	{{447, 491, 433}, {451, 469, 413}, {448, 492, 434}},
	{{449, 493, 435}, {451, 469, 413}, {450, 466, 410}},
	{{31, 183, 178}, {450, 466, 410}, {32, 150, 147}},
	{{361, 432, 377}, {12, 173, 169}, {366, 484, 427}},
	{{362, 434, 379}, {366, 484, 427}, {442, 485, 428}},
	{{360, 437, 382}, {442, 485, 428}, {443, 486, 429}},
	{{360, 437, 382}, {444, 487, 430}, {364, 436, 381}},
	{{364, 436, 381}, {445, 488, 431}, {363, 438, 383}},
	{{363, 442, 383}, {446, 490, 432}, {390, 440, 385}},
	{{390, 440, 385}, {447, 491, 433}, {394, 448, 392}},
	{{394, 448, 392}, {448, 492, 434}, {397, 446, 390}},
	{{397, 446, 390}, {449, 493, 435}, {398, 444, 388}},
	{{18, 119, 117}, {449, 493, 435}, {31, 183, 178}},
	{{298, 494, 436}, {504, 495, 437}, {336, 496, 438}},
	{{299, 497, 439}, {336, 496, 438}, {342, 498, 440}},
	{{300, 499, 441}, {342, 498, 440}, {350, 500, 442}},
	{{301, 501, 443}, {350, 500, 442}, {355, 502, 444}},
	{{317, 503, 445}, {370, 504, 446}, {286, 505, 447}},
	{{286, 505, 447}, {372, 506, 448}, {287, 507, 449}},
	{{287, 507, 449}, {376, 508, 450}, {288, 509, 451}},
	{{288, 509, 451}, {377, 510, 452}, {289, 511, 453}},
	{{289, 511, 453}, {381, 512, 454}, {290, 513, 455}},
	{{385, 422, 367}, {290, 513, 455}, {381, 512, 454}},
	{{395, 427, 372}, {16, 205, 196}, {17, 98, 97}},
	{{396, 429, 374}, {389, 514, 456}, {395, 427, 372}},
	{{358, 515, 364}, {357, 381, 329}, {359, 384, 332}},
	{{356, 389, 337}, {333, 516, 457}, {357, 381, 329}},
	{{337, 517, 458}, {342, 498, 440}, {336, 496, 438}},
	{{341, 366, 314}, {350, 500, 442}, {342, 498, 440}},
	{{349, 380, 328}, {355, 502, 444}, {350, 500, 442}},
	{{368, 392, 340}, {355, 502, 444}, {354, 379, 327}},
	{{371, 400, 348}, {370, 504, 446}, {369, 398, 346}},
	{{375, 406, 353}, {372, 506, 448}, {371, 400, 348}},
	{{378, 409, 356}, {376, 508, 450}, {375, 406, 353}},
	{{377, 510, 452}, {382, 411, 358}, {381, 512, 454}},
	{{386, 415, 362}, {381, 512, 454}, {382, 411, 358}},
	{{386, 415, 362}, {388, 518, 459}, {385, 422, 367}},
	{{389, 514, 456}, {467, 414, 361}, {387, 413, 360}},
	{{389, 514, 456}, {36, 86, 86}, {16, 205, 196}},
	{{428, 519, 460}, {470, 520, 461}, {429, 521, 462}},
	{{427, 522, 463}, {469, 523, 464}, {428, 519, 460}},
	{{425, 524, 407}, {471, 525, 465}, {427, 522, 463}},
	{{434, 526, 466}, {472, 527, 467}, {407, 528, 395}},
	{{433, 529, 468}, {473, 530, 469}, {472, 527, 467}},
	{{432, 531, 470}, {474, 532, 471}, {473, 530, 469}},
	{{430, 533, 472}, {474, 532, 471}, {431, 534, 473}},
	{{429, 521, 462}, {475, 535, 474}, {430, 533, 472}},
	{{534, 536, 475}, {411, 537, 396}, {410, 538, 394}},
	{{413, 539, 476}, {520, 540, 477}, {416, 541, 399}},
	{{416, 541, 399}, {521, 542, 478}, {414, 543, 398}},
	{{521, 542, 478}, {415, 544, 401}, {414, 543, 398}},
	{{415, 544, 401}, {523, 545, 479}, {422, 546, 403}},
	{{422, 546, 403}, {524, 547, 480}, {424, 548, 404}},
	{{424, 548, 404}, {525, 549, 481}, {468, 550, 406}},
	{{468, 551, 406}, {526, 552, 482}, {471, 525, 465}},
	{{471, 525, 465}, {527, 553, 483}, {469, 523, 464}},
	{{469, 523, 464}, {528, 554, 484}, {470, 520, 461}},
	{{470, 520, 461}, {529, 555, 485}, {475, 535, 474}},
	{{529, 555, 485}, {474, 532, 471}, {475, 535, 474}},
	{{530, 556, 486}, {473, 530, 469}, {474, 532, 471}},
	{{531, 557, 487}, {472, 527, 467}, {473, 530, 469}},
	{{532, 558, 488}, {407, 528, 395}, {472, 527, 467}},
	{{533, 559, 489}, {410, 538, 394}, {407, 528, 395}},
	{{368, 560, 340}, {281, 561, 490}, {476, 396, 344}},
	{{367, 562, 491}, {369, 398, 346}, {370, 504, 446}},
	{{368, 560, 340}, {476, 396, 344}, {367, 562, 491}},
	{{477, 563, 492}, {2, 6, 6}, {269, 311, 261}},
	{{478, 564, 493}, {269, 311, 261}, {270, 313, 263}},
	{{479, 565, 494}, {270, 313, 263}, {271, 315, 265}},
	{{480, 566, 495}, {271, 315, 265}, {272, 317, 267}},
	{{481, 567, 496}, {272, 317, 267}, {273, 319, 269}},
	{{481, 567, 496}, {274, 322, 272}, {482, 568, 497}},
	{{482, 568, 497}, {275, 324, 274}, {483, 569, 498}},
	{{484, 570, 499}, {483, 569, 498}, {275, 324, 274}},
	{{484, 570, 499}, {276, 326, 276}, {485, 571, 500}},
	{{38, 572, 258}, {276, 326, 276}, {3, 328, 277}},
	{{277, 573, 342}, {37, 290, 250}, {477, 563, 492}},
	{{278, 574, 343}, {477, 563, 492}, {478, 564, 493}},
	{{279, 575, 341}, {478, 564, 493}, {479, 565, 494}},
	{{279, 575, 341}, {480, 566, 495}, {280, 576, 339}},
	{{281, 577, 490}, {480, 566, 495}, {481, 567, 496}},
	{{281, 577, 490}, {482, 568, 497}, {282, 578, 345}},
	{{282, 578, 345}, {483, 569, 498}, {283, 579, 347}},
	{{284, 580, 350}, {483, 569, 498}, {484, 570, 499}},
	{{285, 581, 351}, {484, 570, 499}, {485, 571, 500}},
	{{5, 582, 260}, {485, 571, 500}, {38, 572, 258}},
	{{628, 583, 501}, {98, 584, 502}, {627, 585, 503}},
	{{629, 586, 504}, {99, 587, 505}, {628, 583, 501}},
	{{629, 586, 504}, {88, 588, 506}, {87, 589, 507}},
	{{630, 590, 508}, {89, 591, 509}, {88, 588, 506}},
	{{631, 592, 510}, {90, 593, 511}, {89, 591, 509}},
	{{632, 594, 512}, {83, 595, 513}, {90, 593, 511}},
	{{618, 596, 514}, {91, 597, 515}, {83, 595, 513}},
	{{619, 598, 516}, {92, 599, 517}, {91, 597, 515}},
	{{620, 600, 518}, {93, 601, 519}, {92, 599, 517}},
	{{622, 602, 520}, {93, 603, 519}, {621, 604, 521}},
	{{623, 605, 522}, {94, 606, 523}, {622, 602, 520}},
	{{624, 607, 524}, {95, 608, 525}, {623, 605, 522}},
	{{625, 609, 526}, {96, 610, 527}, {624, 607, 524}},
	{{626, 611, 528}, {97, 612, 529}, {625, 609, 526}},
	{{627, 585, 503}, {84, 613, 530}, {626, 611, 528}},
	{{588, 614, 531}, {603, 615, 532}, {604, 616, 533}},
	{{589, 617, 534}, {602, 618, 535}, {603, 615, 532}},
	{{602, 618, 535}, {591, 619, 536}, {601, 620, 537}},
	{{601, 620, 537}, {592, 621, 538}, {617, 622, 539}},
	{{617, 622, 539}, {593, 623, 540}, {616, 624, 541}},
	{{616, 624, 541}, {594, 625, 542}, {615, 626, 543}},
	{{615, 626, 543}, {595, 627, 544}, {614, 628, 545}},
	{{614, 628, 545}, {596, 629, 546}, {613, 360, 308}},
	{{612, 362, 310}, {598, 630, 547}, {611, 631, 548}},
	{{598, 630, 547}, {610, 632, 549}, {611, 631, 548}},
	{{599, 633, 550}, {609, 634, 551}, {610, 635, 549}},
	{{600, 636, 552}, {608, 637, 553}, {609, 634, 551}},
	{{585, 365, 313}, {606, 638, 554}, {607, 363, 311}},
	{{586, 639, 555}, {605, 640, 556}, {606, 638, 554}},
	{{587, 641, 557}, {604, 616, 533}, {605, 640, 556}},
	{{333, 516, 457}, {296, 642, 558}, {295, 382, 330}},
	{{487, 386, 334}, {486, 643, 559}, {333, 516, 457}},
	{{487, 386, 334}, {502, 644, 560}, {503, 645, 561}},
	{{488, 388, 336}, {501, 646, 562}, {502, 644, 560}},
	{{501, 646, 562}, {489, 647, 563}, {500, 648, 564}},
	{{500, 648, 564}, {6, 649, 565}, {499, 650, 566}},
	{{6, 649, 565}, {490, 651, 567}, {499, 650, 566}},
	{{512, 652, 568}, {497, 653, 569}, {490, 651, 567}},
	{{101, 654, 570}, {496, 655, 571}, {497, 653, 569}},
	{{496, 655, 571}, {491, 47, 47}, {495, 656, 572}},
	{{491, 47, 47}, {493, 188, 181}, {495, 656, 572}},
	{{495, 656, 572}, {494, 191, 184}, {505, 657, 573}},
	{{506, 658, 574}, {495, 656, 572}, {505, 657, 573}},
	{{506, 658, 574}, {497, 653, 569}, {496, 655, 571}},
	{{507, 659, 575}, {490, 651, 567}, {497, 653, 569}},
	{{498, 660, 576}, {499, 650, 566}, {490, 651, 567}},
	{{499, 650, 566}, {509, 661, 577}, {500, 648, 564}},
	{{500, 648, 564}, {335, 662, 578}, {501, 646, 562}},
	{{335, 662, 578}, {502, 644, 560}, {501, 646, 562}},
	{{510, 663, 579}, {502, 644, 560}, {334, 664, 580}},
	{{503, 645, 561}, {504, 495, 437}, {486, 643, 559}},
	{{486, 643, 559}, {297, 665, 581}, {296, 642, 558}},
	{{505, 657, 573}, {102, 193, 186}, {103, 209, 199}},
	{{506, 658, 574}, {103, 209, 199}, {104, 24, 24}},
	{{507, 659, 575}, {104, 24, 24}, {106, 30, 30}},
	{{498, 660, 576}, {106, 30, 30}, {105, 27, 27}},
	{{105, 27, 27}, {508, 666, 582}, {498, 660, 576}},
	{{340, 369, 317}, {508, 666, 582}, {7, 29, 29}},
	{{509, 661, 577}, {339, 371, 319}, {335, 662, 578}},
	{{338, 367, 315}, {335, 662, 578}, {339, 371, 319}},
	{{337, 517, 458}, {334, 664, 580}, {338, 367, 315}},
	{{510, 663, 579}, {336, 496, 438}, {504, 495, 437}},
	{{488, 388, 336}, {365, 482, 425}, {511, 667, 583}},
	{{511, 667, 583}, {466, 483, 426}, {489, 647, 563}},
	{{35, 171, 167}, {489, 647, 563}, {466, 483, 426}},
	{{35, 171, 167}, {512, 652, 568}, {6, 649, 565}},
	{{101, 654, 570}, {222, 169, 165}, {230, 167, 163}},
	{{101, 654, 570}, {229, 165, 161}, {100, 48, 48}},
	{{126, 46, 46}, {229, 165, 161}, {228, 163, 159}},
	{{228, 163, 159}, {127, 49, 49}, {126, 46, 46}},
	{{227, 160, 157}, {150, 97, 96}, {127, 90, 49}},
	{{226, 158, 155}, {153, 96, 95}, {150, 97, 96}},
	{{225, 156, 153}, {158, 102, 101}, {153, 96, 95}},
	{{224, 153, 150}, {157, 99, 98}, {158, 102, 101}},
	{{513, 100, 99}, {223, 151, 148}, {34, 465, 409}},
	{{513, 100, 99}, {459, 464, 408}, {514, 426, 371}},
	{{460, 467, 411}, {514, 426, 371}, {459, 464, 408}},
	{{461, 471, 415}, {515, 428, 373}, {460, 467, 411}},
	{{462, 473, 417}, {516, 424, 369}, {461, 471, 415}},
	{{463, 668, 419}, {517, 425, 370}, {462, 473, 417}},
	{{464, 478, 421}, {518, 390, 338}, {463, 475, 419}},
	{{519, 387, 335}, {465, 480, 423}, {488, 388, 336}},
	{{181, 143, 140}, {30, 669, 584}, {182, 670, 585}},
	{{418, 456, 400}, {30, 669, 584}, {29, 141, 138}},
	{{421, 458, 402}, {417, 671, 586}, {418, 456, 400}},
	{{423, 461, 405}, {420, 672, 587}, {421, 458, 402}},
	{{423, 461, 405}, {425, 463, 407}, {426, 673, 588}},
	{{425, 463, 407}, {441, 674, 589}, {426, 673, 588}},
	{{428, 675, 460}, {441, 674, 589}, {427, 676, 463}},
	{{429, 677, 462}, {440, 678, 590}, {428, 679, 460}},
	{{430, 680, 472}, {439, 681, 591}, {429, 677, 462}},
	{{430, 680, 472}, {437, 682, 592}, {438, 683, 593}},
	{{431, 684, 473}, {436, 685, 594}, {437, 682, 592}},
	{{432, 686, 470}, {435, 687, 595}, {436, 685, 594}},
	{{433, 688, 468}, {408, 689, 596}, {435, 687, 595}},
	{{434, 690, 466}, {409, 691, 597}, {408, 689, 596}},
	{{21, 127, 125}, {409, 691, 597}, {407, 451, 395}},
	{{21, 127, 125}, {173, 692, 598}, {22, 693, 599}},
	{{197, 694, 224}, {173, 692, 598}, {171, 129, 127}},
	{{196, 695, 226}, {172, 696, 600}, {197, 694, 224}},
	{{195, 697, 228}, {198, 698, 601}, {196, 695, 226}},
	{{194, 699, 230}, {199, 700, 602}, {195, 697, 228}},
	{{193, 701, 231}, {200, 702, 603}, {194, 699, 230}},
	{{193, 701, 231}, {202, 703, 604}, {201, 704, 605}},
	{{192, 705, 233}, {203, 706, 606}, {202, 703, 604}},
	{{191, 707, 218}, {204, 708, 607}, {203, 709, 606}},
	{{189, 710, 223}, {204, 708, 607}, {190, 711, 221}},
	{{189, 710, 223}, {186, 148, 145}, {188, 712, 608}},
	{{186, 148, 145}, {183, 713, 609}, {188, 712, 608}},
	{{184, 145, 142}, {182, 670, 585}, {183, 713, 609}},
	{{426, 673, 588}, {419, 445, 389}, {420, 672, 587}},
	{{441, 674, 589}, {406, 447, 391}, {426, 673, 588}},
	{{440, 714, 590}, {404, 449, 393}, {441, 674, 589}},
	{{439, 681, 591}, {403, 715, 386}, {440, 678, 590}},
	{{438, 683, 593}, {402, 439, 384}, {439, 681, 591}},
	{{438, 683, 593}, {437, 682, 592}, {401, 435, 380}},
	{{437, 682, 592}, {400, 433, 378}, {401, 435, 380}},
	{{436, 685, 594}, {435, 687, 595}, {400, 433, 378}},
	{{435, 687, 595}, {399, 430, 375}, {400, 433, 378}},
	{{408, 689, 596}, {409, 691, 597}, {399, 430, 375}},
	{{409, 691, 597}, {19, 431, 376}, {399, 430, 375}},
	{{173, 692, 598}, {19, 431, 376}, {22, 693, 599}},
	{{173, 692, 598}, {172, 696, 600}, {162, 106, 105}},
	{{198, 698, 601}, {162, 106, 105}, {172, 696, 600}},
	{{198, 698, 601}, {199, 700, 602}, {163, 108, 107}},
	{{200, 702, 603}, {163, 108, 107}, {199, 700, 602}},
	{{200, 702, 603}, {201, 704, 605}, {164, 110, 109}},
	{{201, 704, 605}, {165, 113, 112}, {164, 110, 109}},
	{{202, 703, 604}, {166, 115, 114}, {165, 113, 112}},
	{{203, 709, 606}, {167, 118, 116}, {166, 117, 114}},
	{{204, 708, 607}, {170, 125, 123}, {167, 118, 116}},
	{{188, 712, 608}, {169, 123, 121}, {170, 125, 123}},
	{{183, 713, 609}, {168, 120, 118}, {169, 123, 121}},
	{{182, 670, 585}, {20, 121, 119}, {168, 120, 118}},
	{{417, 671, 586}, {20, 121, 119}, {30, 669, 584}},
	{{420, 672, 587}, {405, 443, 387}, {417, 671, 586}},
	{{355, 502, 444}, {317, 716, 445}, {301, 501, 443}},
	{{551, 233, 211}, {570, 717, 610}, {571, 718, 611}},
	{{552, 234, 212}, {571, 718, 611}, {572, 719, 612}},
	{{552, 234, 212}, {573, 720, 613}, {553, 231, 210}},
	{{553, 721, 210}, {574, 722, 614}, {554, 229, 208}},
	{{554, 229, 208}, {575, 723, 615}, {555, 226, 207}},
	{{555, 226, 207}, {576, 724, 616}, {556, 224, 206}},
	{{556, 224, 206}, {577, 725, 617}, {557, 223, 205}},
	{{557, 223, 205}, {578, 726, 618}, {558, 221, 204}},
	{{558, 221, 204}, {579, 727, 619}, {559, 219, 203}},
	{{559, 219, 203}, {580, 728, 620}, {560, 217, 202}},
	{{581, 729, 621}, {560, 217, 202}, {580, 728, 620}},
	{{561, 215, 201}, {582, 730, 622}, {562, 212, 200}},
	{{563, 244, 217}, {582, 730, 622}, {583, 731, 623}},
	{{564, 242, 216}, {583, 731, 623}, {567, 732, 624}},
	{{565, 240, 215}, {567, 732, 624}, {568, 733, 625}},
	{{566, 238, 214}, {568, 733, 625}, {569, 734, 626}},
	{{550, 235, 213}, {569, 734, 626}, {570, 717, 610}},
	{{568, 733, 625}, {88, 588, 506}, {89, 591, 509}},
	{{569, 734, 626}, {89, 591, 509}, {90, 593, 511}},
	{{570, 717, 610}, {90, 593, 511}, {83, 595, 513}},
	{{571, 718, 611}, {83, 595, 513}, {91, 597, 515}},
	{{572, 719, 612}, {91, 597, 515}, {92, 599, 517}},
	{{572, 719, 612}, {93, 601, 519}, {573, 720, 613}},
	{{574, 722, 614}, {93, 603, 519}, {94, 606, 523}},
	{{575, 723, 615}, {574, 722, 614}, {94, 606, 523}},
	{{95, 608, 525}, {575, 723, 615}, {94, 606, 523}},
	{{576, 724, 616}, {96, 610, 527}, {577, 725, 617}},
	{{578, 726, 618}, {577, 725, 617}, {96, 610, 527}},
	{{578, 726, 618}, {97, 612, 529}, {579, 727, 619}},
	{{579, 727, 619}, {84, 613, 530}, {580, 728, 620}},
	{{580, 728, 620}, {98, 584, 502}, {581, 729, 621}},
	{{581, 729, 621}, {99, 587, 505}, {582, 730, 622}},
	{{583, 731, 623}, {99, 587, 505}, {87, 589, 507}},
	{{567, 732, 624}, {87, 589, 507}, {88, 588, 506}},
	{{585, 365, 313}, {295, 735, 330}, {296, 736, 558}},
	{{586, 639, 555}, {296, 736, 558}, {297, 737, 581}},
	{{587, 641, 557}, {297, 737, 581}, {298, 738, 436}},
	{{588, 614, 531}, {298, 738, 436}, {299, 739, 439}},
	{{589, 617, 534}, {299, 739, 439}, {300, 740, 441}},
	{{590, 741, 627}, {300, 740, 441}, {301, 742, 443}},
	{{591, 619, 536}, {301, 742, 443}, {317, 743, 445}},
	{{286, 744, 447}, {591, 619, 536}, {317, 743, 445}},
	{{287, 745, 449}, {592, 621, 538}, {286, 744, 447}},
	{{288, 746, 451}, {593, 623, 540}, {287, 745, 449}},
	{{289, 747, 453}, {594, 625, 542}, {288, 746, 451}},
	{{595, 627, 544}, {290, 748, 455}, {596, 629, 546}},
	{{291, 749, 368}, {596, 629, 546}, {290, 748, 455}},
	{{292, 750, 366}, {597, 361, 309}, {291, 749, 368}},
	{{599, 751, 550}, {292, 750, 366}, {293, 752, 333}},
	{{600, 636, 552}, {293, 753, 333}, {294, 754, 331}},
	{{584, 364, 312}, {294, 754, 331}, {295, 735, 330}},
	{{332, 355, 303}, {602, 618, 535}, {601, 620, 537}},
	{{302, 358, 306}, {603, 615, 532}, {602, 618, 535}},
	{{331, 354, 302}, {604, 616, 533}, {603, 615, 532}},
	{{330, 352, 300}, {605, 640, 556}, {604, 616, 533}},
	{{329, 350, 298}, {606, 638, 554}, {605, 640, 556}},
	{{329, 350, 298}, {607, 363, 311}, {606, 638, 554}},
	{{608, 637, 553}, {328, 348, 296}, {327, 346, 294}},
	{{327, 346, 294}, {609, 634, 551}, {608, 637, 553}},
	{{326, 345, 291}, {609, 634, 551}, {327, 346, 294}},
	{{325, 340, 289}, {610, 632, 549}, {326, 342, 291}},
	{{324, 338, 287}, {611, 631, 548}, {325, 340, 289}},
	{{612, 362, 310}, {323, 336, 285}, {613, 360, 308}},
	{{322, 334, 283}, {613, 360, 308}, {323, 336, 285}},
	{{321, 332, 281}, {614, 628, 545}, {322, 334, 283}},
	{{320, 330, 279}, {615, 626, 543}, {321, 332, 281}},
	{{319, 356, 304}, {616, 624, 541}, {320, 330, 279}},
	{{332, 355, 303}, {617, 622, 539}, {319, 356, 304}},
	{{73, 85, 85}, {152, 93, 92}, {146, 83, 83}},
	{{154, 104, 103}, {152, 93, 92}, {151, 91, 90}},
	{{147, 207, 198}, {154, 104, 103}, {156, 103, 102}},
	{{393, 755, 628}, {388, 518, 459}, {396, 429, 374}},
	{{393, 755, 628}, {392, 756, 629}, {385, 422, 367}},
	{{358, 418, 364}, {633, 419, 365}, {392, 756, 629}},
	{{52, 4, 4}, {42, 8, 8}, {0, 5, 5}},
	{{53, 7, 7}, {44, 10, 10}, {42, 8, 8}},
	{{54, 9, 9}, {43, 12, 12}, {44, 10, 10}},
	{{55, 11, 11}, {46, 14, 14}, {43, 12, 12}},
	{{56, 13, 13}, {45, 16, 16}, {46, 14, 14}},
	{{56, 13, 13}, {249, 17, 17}, {49, 15, 15}},
	{{249, 17, 17}, {57, 19, 19}, {48, 18, 18}},
	{{57, 19, 19}, {58, 21, 21}, {47, 20, 20}},
	{{58, 21, 21}, {3, 757, 277}, {1, 22, 22}},
	{{40, 2, 2}, {43, 12, 12}, {46, 14, 14}},
	{{42, 8, 8}, {44, 10, 10}, {51, 3, 3}},
	{{43, 12, 12}, {40, 2, 2}, {51, 3, 3}},
	{{104, 24, 24}, {103, 209, 199}, {107, 25, 25}},
	{{105, 27, 27}, {110, 31, 31}, {8, 28, 28}},
	{{106, 30, 30}, {111, 32, 32}, {110, 31, 31}},
	{{111, 32, 32}, {106, 30, 30}, {104, 24, 24}},
	{{113, 33, 33}, {112, 37, 37}, {10, 34, 34}},
	{{114, 36, 36}, {115, 38, 38}, {112, 37, 37}},
	{{115, 38, 38}, {114, 36, 36}, {116, 39, 39}},
	{{116, 39, 39}, {118, 45, 45}, {121, 41, 41}},
	{{86, 42, 42}, {120, 52, 52}, {119, 43, 43}},
	{{114, 36, 36}, {111, 32, 32}, {108, 26, 26}},
	{{108, 26, 26}, {107, 25, 25}, {118, 45, 45}},
	{{9, 35, 35}, {8, 28, 28}, {110, 31, 31}},
	{{113, 33, 33}, {110, 31, 31}, {111, 32, 32}},
	{{126, 46, 46}, {122, 50, 50}, {491, 47, 47}},
	{{127, 49, 49}, {124, 208, 91}, {122, 50, 50}},
	{{85, 51, 51}, {133, 210, 189}, {120, 52, 52}},
	{{62, 53, 53}, {117, 40, 40}, {121, 41, 41}},
	{{4, 56, 56}, {10, 34, 34}, {112, 37, 37}},
	{{115, 38, 38}, {60, 58, 58}, {59, 57, 57}},
	{{117, 40, 40}, {61, 55, 55}, {60, 58, 58}},
	{{64, 59, 59}, {63, 287, 248}, {248, 60, 60}},
	{{65, 62, 62}, {64, 59, 59}, {232, 61, 61}},
	{{13, 67, 67}, {5, 404, 260}, {67, 65, 65}},
	{{138, 64, 64}, {66, 66, 66}, {65, 62, 62}},
	{{137, 68, 68}, {65, 62, 62}, {233, 63, 63}},
	{{139, 70, 70}, {136, 199, 191}, {69, 71, 71}},
	{{140, 73, 73}, {139, 70, 70}, {70, 72, 72}},
	{{138, 64, 64}, {141, 76, 76}, {14, 75, 75}},
	{{137, 68, 68}, {142, 77, 77}, {141, 76, 76}},
	{{142, 77, 77}, {137, 68, 68}, {234, 69, 69}},
	{{144, 79, 79}, {142, 77, 77}, {235, 78, 78}},
	{{15, 81, 81}, {14, 75, 75}, {141, 76, 76}},
	{{145, 82, 82}, {141, 76, 76}, {142, 77, 77}},
	{{146, 83, 83}, {143, 200, 192}, {72, 84, 84}},
	{{36, 86, 86}, {15, 81, 81}, {145, 82, 82}},
	{{239, 87, 87}, {145, 82, 82}, {144, 79, 79}},
	{{144, 79, 79}, {236, 80, 80}, {237, 89, 89}},
	{{127, 90, 49}, {150, 97, 96}, {151, 91, 90}},
	{{152, 93, 92}, {74, 758, 209}, {75, 94, 93}},
	{{153, 96, 95}, {154, 104, 103}, {151, 91, 90}},
	{{17, 98, 97}, {155, 101, 100}, {157, 99, 98}},
	{{155, 101, 100}, {156, 103, 102}, {158, 102, 101}},
	{{153, 96, 95}, {158, 102, 101}, {156, 103, 102}},
	{{11, 105, 104}, {19, 431, 376}, {162, 106, 105}},
	{{129, 107, 106}, {162, 106, 105}, {163, 108, 107}},
	{{130, 109, 108}, {163, 108, 107}, {164, 110, 109}},
	{{132, 112, 111}, {128, 111, 110}, {164, 110, 109}},
	{{131, 114, 113}, {132, 112, 111}, {165, 113, 112}},
	{{149, 116, 115}, {131, 185, 113}, {166, 117, 114}},
	{{18, 119, 117}, {161, 122, 120}, {168, 120, 118}},
	{{161, 122, 120}, {160, 124, 122}, {169, 123, 121}},
	{{160, 124, 122}, {159, 126, 124}, {170, 125, 123}},
	{{159, 126, 124}, {149, 116, 115}, {167, 118, 116}},
	{{21, 127, 125}, {23, 131, 129}, {174, 128, 126}},
	{{24, 130, 128}, {175, 133, 131}, {174, 128, 126}},
	{{25, 132, 130}, {176, 759, 133}, {175, 133, 131}},
	{{26, 134, 132}, {177, 140, 137}, {176, 135, 133}},
	{{28, 137, 134}, {27, 142, 139}, {178, 138, 135}},
	{{26, 134, 132}, {28, 137, 134}, {180, 139, 136}},
	{{29, 141, 138}, {181, 143, 140}, {178, 138, 135}},
	{{184, 145, 142}, {185, 147, 144}, {179, 144, 141}},
	{{184, 145, 142}, {186, 148, 145}, {187, 146, 143}},
	{{186, 148, 145}, {189, 710, 223}, {240, 149, 146}},
	{{32, 150, 147}, {34, 465, 409}, {223, 151, 148}},
	{{213, 152, 149}, {223, 151, 148}, {224, 153, 150}},
	{{215, 155, 152}, {214, 154, 151}, {224, 153, 150}},
	{{216, 157, 154}, {215, 155, 152}, {225, 156, 153}},
	{{217, 159, 156}, {216, 157, 154}, {226, 158, 155}},
	{{218, 161, 158}, {217, 177, 156}, {227, 162, 157}},
	{{219, 164, 160}, {218, 161, 158}, {228, 163, 159}},
	{{220, 166, 162}, {219, 164, 160}, {229, 165, 161}},
	{{221, 168, 164}, {220, 166, 162}, {230, 167, 163}},
	{{33, 170, 166}, {221, 168, 164}, {222, 169, 165}},
	{{231, 172, 168}, {221, 168, 164}, {33, 170, 166}},
	{{205, 174, 170}, {220, 166, 162}, {221, 168, 164}},
	{{205, 174, 170}, {206, 175, 171}, {219, 164, 160}},
	{{206, 175, 171}, {207, 176, 172}, {218, 161, 158}},
	{{207, 176, 172}, {208, 184, 173}, {217, 177, 156}},
	{{208, 178, 173}, {209, 179, 174}, {216, 157, 154}},
	{{209, 179, 174}, {210, 180, 175}, {215, 155, 152}},
	{{210, 180, 175}, {211, 182, 177}, {214, 154, 151}},
	{{212, 181, 176}, {213, 152, 149}, {214, 154, 151}},
	{{31, 183, 178}, {32, 150, 147}, {213, 152, 149}},
	{{129, 107, 106}, {231, 172, 168}, {12, 173, 169}},
	{{130, 109, 108}, {205, 174, 170}, {231, 172, 168}},
	{{128, 111, 110}, {206, 175, 171}, {205, 174, 170}},
	{{128, 111, 110}, {132, 112, 111}, {207, 176, 172}},
	{{132, 112, 111}, {131, 114, 113}, {208, 184, 173}},
	{{131, 185, 113}, {149, 116, 115}, {209, 179, 174}},
	{{149, 116, 115}, {159, 126, 124}, {210, 180, 175}},
	{{159, 126, 124}, {160, 124, 122}, {211, 182, 177}},
	{{160, 124, 122}, {161, 122, 120}, {212, 181, 176}},
	{{18, 119, 117}, {31, 183, 178}, {212, 181, 176}},
	{{492, 186, 179}, {77, 204, 195}, {78, 187, 180}},
	{{79, 189, 182}, {494, 191, 184}, {493, 188, 181}},
	{{80, 190, 183}, {102, 193, 186}, {494, 191, 184}},
	{{81, 192, 185}, {109, 194, 187}, {102, 193, 186}},
	{{82, 44, 44}, {119, 43, 43}, {109, 194, 187}},
	{{85, 195, 51}, {68, 198, 190}, {135, 196, 188}},
	{{68, 198, 190}, {69, 71, 71}, {136, 199, 191}},
	{{71, 74, 74}, {72, 84, 84}, {143, 200, 192}},
	{{125, 201, 94}, {75, 760, 93}, {76, 202, 193}},
	{{123, 203, 194}, {76, 202, 193}, {77, 204, 195}},
	{{155, 101, 100}, {17, 98, 97}, {16, 205, 196}},
	{{156, 103, 102}, {155, 101, 100}, {148, 206, 197}},
	{{124, 92, 91}, {151, 91, 90}, {152, 93, 92}},
	{{124, 208, 91}, {125, 201, 94}, {123, 203, 194}},
	{{122, 50, 50}, {123, 203, 194}, {492, 186, 179}},
	{{103, 209, 199}, {102, 193, 186}, {109, 194, 187}},
	{{107, 25, 25}, {109, 194, 187}, {119, 43, 43}},
	{{118, 45, 45}, {119, 43, 43}, {120, 52, 52}},
	{{134, 54, 54}, {121, 41, 41}, {120, 52, 52}},
	{{233, 63, 63}, {232, 61, 61}, {135, 196, 188}},
	{{234, 69, 69}, {233, 63, 63}, {136, 199, 191}},
	{{235, 78, 78}, {234, 69, 69}, {139, 70, 70}},
	{{236, 80, 80}, {235, 78, 78}, {140, 73, 73}},
	{{237, 89, 89}, {236, 80, 80}, {143, 200, 192}},
	{{147, 207, 198}, {238, 88, 88}, {237, 89, 89}},
	{{238, 88, 88}, {147, 207, 198}, {148, 206, 197}},
	{{36, 86, 86}, {239, 87, 87}, {148, 206, 197}},
	{{86, 211, 42}, {561, 215, 201}, {562, 212, 200}},
	{{82, 214, 44}, {560, 217, 202}, {561, 215, 201}},
	{{81, 216, 185}, {559, 219, 203}, {560, 217, 202}},
	{{80, 218, 183}, {558, 221, 204}, {559, 219, 203}},
	{{79, 220, 182}, {557, 223, 205}, {558, 221, 204}},
	{{78, 222, 180}, {556, 224, 206}, {557, 223, 205}},
	{{556, 224, 206}, {78, 222, 180}, {77, 225, 195}},
	{{76, 227, 193}, {554, 229, 208}, {555, 226, 207}},
	{{75, 228, 93}, {553, 721, 210}, {554, 229, 208}},
	{{74, 230, 209}, {552, 234, 212}, {553, 231, 210}},
	{{74, 230, 209}, {73, 236, 85}, {551, 233, 211}},
	{{550, 235, 213}, {551, 233, 211}, {73, 236, 85}},
	{{72, 237, 84}, {71, 239, 74}, {566, 238, 214}},
	{{71, 239, 74}, {70, 241, 72}, {565, 240, 215}},
	{{70, 241, 72}, {69, 243, 71}, {564, 242, 216}},
	{{69, 243, 71}, {68, 245, 190}, {563, 244, 217}},
	{{68, 245, 190}, {85, 213, 51}, {562, 212, 200}},
	{{191, 246, 218}, {192, 262, 233}, {242, 247, 219}},
	{{190, 249, 221}, {191, 246, 218}, {241, 248, 220}},
	{{189, 251, 223}, {190, 249, 221}, {243, 250, 222}},
	{{197, 253, 224}, {171, 284, 127}, {244, 254, 225}},
	{{196, 255, 226}, {244, 254, 225}, {245, 256, 227}},
	{{195, 257, 228}, {245, 256, 227}, {246, 258, 229}},
	{{193, 260, 231}, {194, 259, 230}, {246, 258, 229}},
	{{192, 262, 233}, {193, 260, 231}, {247, 261, 232}},
	{{547, 269, 236}, {548, 266, 235}, {180, 268, 136}},
	{{179, 271, 141}, {546, 761, 630}, {547, 269, 236}},
	{{545, 272, 237}, {546, 761, 630}, {179, 271, 141}},
	{{544, 274, 238}, {545, 272, 237}, {185, 273, 144}},
	{{543, 276, 239}, {544, 274, 238}, {187, 275, 143}},
	{{542, 278, 240}, {543, 762, 239}, {240, 252, 146}},
	{{541, 279, 241}, {542, 278, 240}, {243, 250, 222}},
	{{540, 280, 242}, {541, 279, 241}, {241, 248, 220}},
	{{539, 281, 243}, {540, 280, 242}, {242, 247, 219}},
	{{246, 258, 229}, {538, 282, 244}, {539, 281, 243}},
	{{245, 256, 227}, {537, 283, 245}, {538, 282, 244}},
	{{244, 254, 225}, {536, 285, 246}, {537, 283, 245}},
	{{171, 284, 127}, {535, 286, 247}, {536, 285, 246}},
	{{174, 265, 126}, {549, 264, 234}, {535, 286, 247}},
	{{63, 287, 248}, {62, 763, 53}, {134, 288, 54}},
	{{133, 197, 189}, {135, 196, 188}, {232, 61, 61}},
	{{250, 289, 249}, {52, 4, 4}, {2, 6, 6}},
	{{251, 291, 251}, {53, 7, 7}, {52, 4, 4}},
	{{252, 292, 252}, {54, 9, 9}, {53, 7, 7}},
	{{253, 293, 253}, {55, 11, 11}, {54, 9, 9}},
	{{254, 294, 254}, {56, 13, 13}, {55, 11, 11}},
	{{254, 294, 254}, {255, 295, 255}, {249, 17, 17}},
	{{255, 295, 255}, {256, 296, 256}, {57, 19, 19}},
	{{257, 297, 257}, {258, 299, 259}, {58, 21, 21}},
	{{38, 298, 258}, {3, 757, 277}, {58, 21, 21}},
	{{59, 300, 57}, {250, 289, 249}, {37, 290, 250}},
	{{60, 302, 58}, {251, 291, 251}, {250, 289, 249}},
	{{61, 303, 55}, {252, 292, 252}, {251, 291, 251}},
	{{61, 303, 55}, {62, 305, 53}, {253, 293, 253}},
	{{63, 304, 248}, {254, 294, 254}, {253, 293, 253}},
	{{63, 304, 248}, {64, 306, 59}, {255, 295, 255}},
	{{64, 306, 59}, {65, 308, 62}, {256, 296, 256}},
	{{66, 307, 66}, {257, 297, 257}, {256, 296, 256}},
	{{67, 309, 65}, {258, 299, 259}, {257, 297, 257}},
	{{5, 310, 260}, {38, 298, 258}, {258, 299, 259}},
	{{269, 311, 261}, {2, 6, 6}, {0, 5, 5}},
	{{270, 313, 263}, {269, 311, 261}, {260, 312, 262}},
	{{271, 315, 265}, {270, 313, 263}, {262, 314, 264}},
	{{272, 317, 267}, {271, 315, 265}, {261, 316, 266}},
	{{273, 319, 269}, {272, 317, 267}, {263, 318, 268}},
	{{273, 319, 269}, {267, 320, 270}, {266, 321, 271}},
	{{274, 322, 272}, {266, 321, 271}, {265, 323, 273}},
	{{275, 324, 274}, {265, 323, 273}, {264, 325, 275}},
	{{276, 326, 276}, {264, 325, 275}, {1, 327, 22}},
	{{263, 318, 268}, {261, 316, 266}, {259, 764, 631}},
	{{268, 765, 632}, {260, 312, 262}, {0, 5, 5}},
	{{303, 329, 278}, {319, 356, 304}, {320, 330, 279}},
	{{304, 331, 280}, {320, 330, 279}, {321, 332, 281}},
	{{305, 333, 282}, {321, 332, 281}, {322, 334, 283}},
	{{306, 335, 284}, {322, 334, 283}, {323, 336, 285}},
	{{324, 338, 287}, {308, 339, 288}, {307, 337, 286}},
	{{308, 339, 288}, {324, 338, 287}, {325, 340, 289}},
	{{309, 341, 290}, {325, 340, 289}, {326, 342, 291}},
	{{311, 344, 293}, {310, 766, 292}, {326, 345, 291}},
	{{312, 347, 295}, {311, 344, 293}, {327, 346, 294}},
	{{313, 349, 297}, {312, 347, 295}, {328, 348, 296}},
	{{314, 351, 299}, {313, 349, 297}, {329, 350, 298}},
	{{315, 353, 301}, {314, 351, 299}, {330, 352, 300}},
	{{303, 329, 278}, {318, 357, 305}, {332, 355, 303}},
	{{318, 357, 305}, {316, 359, 307}, {302, 358, 306}},
	{{316, 359, 307}, {315, 353, 301}, {331, 354, 302}},
	{{613, 360, 308}, {596, 629, 546}, {597, 361, 309}},
	{{607, 363, 311}, {608, 637, 553}, {584, 364, 312}},
	{{341, 366, 314}, {337, 517, 458}, {338, 367, 315}},
	{{340, 369, 317}, {7, 29, 29}, {8, 28, 28}},
	{{339, 371, 319}, {340, 369, 317}, {343, 370, 318}},
	{{344, 372, 320}, {345, 368, 316}, {338, 367, 315}},
	{{346, 373, 321}, {9, 35, 35}, {10, 34, 34}},
	{{347, 375, 323}, {346, 373, 321}, {351, 374, 322}},
	{{348, 377, 325}, {347, 375, 323}, {352, 376, 324}},
	{{354, 379, 327}, {349, 380, 328}, {348, 377, 325}},
	{{345, 368, 316}, {344, 372, 320}, {347, 375, 323}},
	{{349, 380, 328}, {341, 366, 314}, {345, 368, 316}},
	{{9, 35, 35}, {346, 373, 321}, {343, 370, 318}},
	{{346, 373, 321}, {347, 375, 323}, {344, 372, 320}},
	{{357, 381, 329}, {333, 516, 457}, {295, 382, 330}},
	{{359, 384, 332}, {357, 381, 329}, {294, 383, 331}},
	{{487, 386, 334}, {356, 389, 337}, {519, 387, 335}},
	{{356, 389, 337}, {358, 515, 364}, {518, 390, 338}},
	{{354, 379, 327}, {353, 378, 326}, {280, 391, 339}},
	{{4, 56, 56}, {277, 394, 342}, {351, 374, 322}},
	{{352, 376, 324}, {351, 374, 322}, {277, 394, 342}},
	{{353, 378, 326}, {352, 376, 324}, {278, 395, 343}},
	{{476, 396, 344}, {281, 561, 490}, {282, 397, 345}},
	{{369, 398, 346}, {282, 397, 345}, {283, 399, 347}},
	{{13, 67, 67}, {374, 401, 349}, {285, 403, 351}},
	{{374, 401, 349}, {373, 405, 352}, {283, 399, 347}},
	{{371, 400, 348}, {283, 399, 347}, {373, 405, 352}},
	{{374, 401, 349}, {13, 67, 67}, {14, 75, 75}},
	{{373, 405, 352}, {374, 401, 349}, {379, 407, 354}},
	{{375, 406, 353}, {373, 405, 352}, {380, 408, 355}},
	{{378, 409, 356}, {380, 408, 355}, {383, 410, 357}},
	{{15, 81, 81}, {384, 412, 359}, {379, 407, 354}},
	{{384, 412, 359}, {383, 410, 357}, {380, 408, 355}},
	{{36, 86, 86}, {387, 413, 360}, {384, 412, 359}},
	{{387, 413, 360}, {467, 414, 361}, {383, 410, 357}},
	{{382, 411, 358}, {383, 410, 357}, {467, 414, 361}},
	{{391, 416, 363}, {517, 425, 370}, {518, 417, 338}},
	{{292, 421, 366}, {392, 756, 629}, {633, 419, 365}},
	{{633, 419, 365}, {359, 767, 332}, {293, 420, 333}},
	{{385, 422, 367}, {392, 756, 629}, {292, 421, 366}},
	{{391, 416, 363}, {393, 755, 628}, {516, 424, 369}},
	{{17, 98, 97}, {513, 100, 99}, {514, 426, 371}},
	{{395, 427, 372}, {514, 426, 371}, {515, 428, 373}},
	{{516, 424, 369}, {393, 755, 628}, {396, 429, 374}},
	{{11, 105, 104}, {361, 432, 377}, {399, 430, 375}},
	{{361, 432, 377}, {362, 434, 379}, {400, 433, 378}},
	{{362, 434, 379}, {360, 437, 382}, {401, 435, 380}},
	{{364, 436, 381}, {402, 439, 384}, {401, 435, 380}},
	{{363, 438, 383}, {403, 715, 386}, {402, 439, 384}},
	{{390, 440, 385}, {404, 449, 393}, {403, 441, 386}},
	{{18, 119, 117}, {20, 121, 119}, {405, 443, 387}},
	{{398, 444, 388}, {405, 443, 387}, {419, 445, 389}},
	{{397, 446, 390}, {419, 445, 389}, {406, 447, 391}},
	{{390, 440, 385}, {394, 448, 392}, {406, 447, 391}},
	{{410, 450, 394}, {23, 131, 129}, {21, 127, 125}},
	{{410, 450, 394}, {411, 452, 396}, {24, 130, 128}},
	{{411, 452, 396}, {412, 768, 397}, {25, 132, 130}},
	{{412, 453, 397}, {413, 769, 476}, {26, 134, 132}},
	{{414, 454, 398}, {27, 142, 139}, {28, 137, 134}},
	{{26, 134, 132}, {413, 769, 476}, {416, 455, 399}},
	{{29, 141, 138}, {27, 142, 139}, {414, 454, 398}},
	{{421, 458, 402}, {418, 456, 400}, {415, 457, 401}},
	{{421, 458, 402}, {422, 459, 403}, {424, 460, 404}},
	{{423, 461, 405}, {424, 460, 404}, {468, 462, 406}},
	{{32, 150, 147}, {450, 466, 410}, {459, 464, 408}},
	{{450, 466, 410}, {451, 469, 413}, {460, 467, 411}},
	{{452, 468, 412}, {461, 471, 415}, {460, 467, 411}},
	{{453, 470, 414}, {462, 473, 417}, {461, 471, 415}},
	{{454, 472, 416}, {463, 668, 419}, {462, 473, 417}},
	{{455, 474, 418}, {464, 478, 421}, {463, 475, 419}},
	{{456, 477, 420}, {465, 480, 423}, {464, 478, 421}},
	{{457, 479, 422}, {365, 482, 425}, {465, 480, 423}},
	{{458, 481, 424}, {466, 483, 426}, {365, 482, 425}},
	{{33, 170, 166}, {35, 171, 167}, {466, 483, 426}},
	{{366, 484, 427}, {12, 173, 169}, {33, 170, 166}},
	{{442, 485, 428}, {366, 484, 427}, {458, 481, 424}},
	{{442, 485, 428}, {457, 479, 422}, {456, 477, 420}},
	{{443, 486, 429}, {456, 477, 420}, {455, 474, 418}},
	{{444, 487, 430}, {455, 474, 418}, {454, 476, 416}},
	{{445, 489, 431}, {454, 472, 416}, {453, 470, 414}},
	{{446, 490, 432}, {453, 470, 414}, {452, 468, 412}},
	{{447, 491, 433}, {452, 468, 412}, {451, 469, 413}},
	{{449, 493, 435}, {448, 492, 434}, {451, 469, 413}},
	{{31, 183, 178}, {449, 493, 435}, {450, 466, 410}},
	{{361, 432, 377}, {11, 105, 104}, {12, 173, 169}},
	{{362, 434, 379}, {361, 432, 377}, {366, 484, 427}},
	{{360, 437, 382}, {362, 434, 379}, {442, 485, 428}},
	{{360, 437, 382}, {443, 486, 429}, {444, 487, 430}},
	{{364, 436, 381}, {444, 487, 430}, {445, 488, 431}},
	{{363, 442, 383}, {445, 489, 431}, {446, 490, 432}},
	{{390, 440, 385}, {446, 490, 432}, {447, 491, 433}},
	{{394, 448, 392}, {447, 491, 433}, {448, 492, 434}},
	{{397, 446, 390}, {448, 492, 434}, {449, 493, 435}},
	{{18, 119, 117}, {398, 444, 388}, {449, 493, 435}},
	{{298, 494, 436}, {297, 665, 581}, {504, 495, 437}},
	{{299, 497, 439}, {298, 494, 436}, {336, 496, 438}},
	{{300, 499, 441}, {299, 497, 439}, {342, 498, 440}},
	{{301, 501, 443}, {300, 499, 441}, {350, 500, 442}},
	{{317, 503, 445}, {367, 562, 491}, {370, 504, 446}},
	{{286, 505, 447}, {370, 504, 446}, {372, 506, 448}},
	{{287, 507, 449}, {372, 506, 448}, {376, 508, 450}},
	{{288, 509, 451}, {376, 508, 450}, {377, 510, 452}},
	{{289, 511, 453}, {377, 510, 452}, {381, 512, 454}},
	{{385, 422, 367}, {291, 423, 368}, {290, 513, 455}},
	{{395, 427, 372}, {389, 514, 456}, {16, 205, 196}},
	{{396, 429, 374}, {388, 518, 459}, {389, 514, 456}},
	{{358, 515, 364}, {356, 389, 337}, {357, 381, 329}},
	{{356, 389, 337}, {487, 386, 334}, {333, 516, 457}},
	{{337, 517, 458}, {341, 366, 314}, {342, 498, 440}},
	{{341, 366, 314}, {349, 380, 328}, {350, 500, 442}},
	{{349, 380, 328}, {354, 379, 327}, {355, 502, 444}},
	{{368, 392, 340}, {367, 770, 491}, {355, 502, 444}},
	{{371, 400, 348}, {372, 506, 448}, {370, 504, 446}},
	{{375, 406, 353}, {376, 508, 450}, {372, 506, 448}},
	{{378, 409, 356}, {377, 510, 452}, {376, 508, 450}},
	{{377, 510, 452}, {378, 409, 356}, {382, 411, 358}},
	{{386, 415, 362}, {385, 422, 367}, {381, 512, 454}},
	{{386, 415, 362}, {467, 414, 361}, {388, 518, 459}},
	{{389, 514, 456}, {388, 518, 459}, {467, 414, 361}},
	{{389, 514, 456}, {387, 413, 360}, {36, 86, 86}},
	{{428, 519, 460}, {469, 523, 464}, {470, 520, 461}},
	{{427, 522, 463}, {471, 525, 465}, {469, 523, 464}},
	{{425, 524, 407}, {468, 551, 406}, {471, 525, 465}},
	{{434, 526, 466}, {433, 529, 468}, {472, 527, 467}},
	{{433, 529, 468}, {432, 531, 470}, {473, 530, 469}},
	{{432, 531, 470}, {431, 534, 473}, {474, 532, 471}},
	{{430, 533, 472}, {475, 535, 474}, {474, 532, 471}},
	{{429, 521, 462}, {470, 520, 461}, {475, 535, 474}},
	{{416, 541, 399}, {520, 540, 477}, {521, 542, 478}},
	{{521, 542, 478}, {522, 771, 633}, {415, 544, 401}},
	{{415, 544, 401}, {522, 771, 633}, {523, 545, 479}},
	{{422, 546, 403}, {523, 545, 479}, {524, 547, 480}},
	{{424, 548, 404}, {524, 547, 480}, {525, 549, 481}},
	{{468, 551, 406}, {525, 772, 481}, {526, 552, 482}},
	{{471, 525, 465}, {526, 552, 482}, {527, 553, 483}},
	{{469, 523, 464}, {527, 553, 483}, {528, 554, 484}},
	{{470, 520, 461}, {528, 554, 484}, {529, 555, 485}},
	{{529, 555, 485}, {530, 556, 486}, {474, 532, 471}},
	{{530, 556, 486}, {531, 557, 487}, {473, 530, 469}},
	{{531, 557, 487}, {532, 558, 488}, {472, 527, 467}},
	{{532, 558, 488}, {533, 559, 489}, {407, 528, 395}},
	{{533, 559, 489}, {534, 536, 475}, {410, 538, 394}},
	{{368, 560, 340}, {280, 773, 339}, {281, 561, 490}},
	{{367, 562, 491}, {476, 396, 344}, {369, 398, 346}},
	{{477, 563, 492}, {37, 290, 250}, {2, 6, 6}},
	{{478, 564, 493}, {477, 563, 492}, {269, 311, 261}},
	{{479, 565, 494}, {478, 564, 493}, {270, 313, 263}},
	{{480, 566, 495}, {479, 565, 494}, {271, 315, 265}},
	{{481, 567, 496}, {480, 566, 495}, {272, 317, 267}},
	{{481, 567, 496}, {273, 319, 269}, {274, 322, 272}},
	{{482, 568, 497}, {274, 322, 272}, {275, 324, 274}},
	{{484, 570, 499}, {275, 324, 274}, {276, 326, 276}},
	{{38, 572, 258}, {485, 571, 500}, {276, 326, 276}},
	{{277, 573, 342}, {4, 301, 56}, {37, 290, 250}},
	{{278, 574, 343}, {277, 573, 342}, {477, 563, 492}},
	{{279, 575, 341}, {278, 574, 343}, {478, 564, 493}},
	{{279, 575, 341}, {479, 565, 494}, {480, 566, 495}},
	{{281, 577, 490}, {280, 576, 339}, {480, 566, 495}},
	{{281, 577, 490}, {481, 567, 496}, {482, 568, 497}},
	{{282, 578, 345}, {482, 568, 497}, {483, 569, 498}},
	{{284, 580, 350}, {283, 579, 347}, {483, 569, 498}},
	{{285, 581, 351}, {284, 580, 350}, {484, 570, 499}},
	{{5, 582, 260}, {285, 581, 351}, {485, 571, 500}},
	{{628, 583, 501}, {99, 587, 505}, {98, 584, 502}},
	{{629, 586, 504}, {87, 589, 507}, {99, 587, 505}},
	{{629, 586, 504}, {630, 590, 508}, {88, 588, 506}},
	{{630, 590, 508}, {631, 592, 510}, {89, 591, 509}},
	{{631, 592, 510}, {632, 594, 512}, {90, 593, 511}},
	{{632, 594, 512}, {618, 596, 514}, {83, 595, 513}},
	{{618, 596, 514}, {619, 598, 516}, {91, 597, 515}},
	{{619, 598, 516}, {620, 600, 518}, {92, 599, 517}},
	{{620, 600, 518}, {621, 774, 521}, {93, 601, 519}},
	{{622, 602, 520}, {94, 606, 523}, {93, 603, 519}},
	{{623, 605, 522}, {95, 608, 525}, {94, 606, 523}},
	{{624, 607, 524}, {96, 610, 527}, {95, 608, 525}},
	{{625, 609, 526}, {97, 612, 529}, {96, 610, 527}},
	{{626, 611, 528}, {84, 613, 530}, {97, 612, 529}},
	{{627, 585, 503}, {98, 584, 502}, {84, 613, 530}},
	{{588, 614, 531}, {589, 617, 534}, {603, 615, 532}},
	{{589, 617, 534}, {590, 741, 627}, {602, 618, 535}},
	{{602, 618, 535}, {590, 741, 627}, {591, 619, 536}},
	{{601, 620, 537}, {591, 619, 536}, {592, 621, 538}},
	{{617, 622, 539}, {592, 621, 538}, {593, 623, 540}},
	{{616, 624, 541}, {593, 623, 540}, {594, 625, 542}},
	{{615, 626, 543}, {594, 625, 542}, {595, 627, 544}},
	{{614, 628, 545}, {595, 627, 544}, {596, 629, 546}},
	{{612, 362, 310}, {597, 361, 309}, {598, 630, 547}},
	{{598, 630, 547}, {599, 751, 550}, {610, 632, 549}},
	{{599, 633, 550}, {600, 636, 552}, {609, 634, 551}},
	{{600, 636, 552}, {584, 364, 312}, {608, 637, 553}},
	{{585, 365, 313}, {586, 639, 555}, {606, 638, 554}},
	{{586, 639, 555}, {587, 641, 557}, {605, 640, 556}},
	{{587, 641, 557}, {588, 614, 531}, {604, 616, 533}},
	{{333, 516, 457}, {486, 643, 559}, {296, 642, 558}},
	{{487, 386, 334}, {503, 645, 561}, {486, 643, 559}},
	{{487, 386, 334}, {488, 388, 336}, {502, 644, 560}},
	{{488, 388, 336}, {511, 667, 583}, {501, 646, 562}},
	{{501, 646, 562}, {511, 667, 583}, {489, 647, 563}},
	{{500, 648, 564}, {489, 647, 563}, {6, 649, 565}},
	{{6, 649, 565}, {512, 652, 568}, {490, 651, 567}},
	{{512, 652, 568}, {101, 654, 570}, {497, 653, 569}},
	{{101, 654, 570}, {100, 48, 48}, {496, 655, 571}},
	{{496, 655, 571}, {100, 48, 48}, {491, 47, 47}},
	{{491, 47, 47}, {492, 186, 179}, {493, 188, 181}},
	{{495, 656, 572}, {493, 188, 181}, {494, 191, 184}},
	{{506, 658, 574}, {496, 655, 571}, {495, 656, 572}},
	{{506, 658, 574}, {507, 659, 575}, {497, 653, 569}},
	{{507, 659, 575}, {498, 660, 576}, {490, 651, 567}},
	{{498, 660, 576}, {508, 666, 582}, {499, 650, 566}},
	{{499, 650, 566}, {508, 666, 582}, {509, 661, 577}},
	{{500, 648, 564}, {509, 661, 577}, {335, 662, 578}},
	{{335, 662, 578}, {334, 664, 580}, {502, 644, 560}},
	{{510, 663, 579}, {503, 645, 561}, {502, 644, 560}},
	{{503, 645, 561}, {510, 663, 579}, {504, 495, 437}},
	{{486, 643, 559}, {504, 495, 437}, {297, 665, 581}},
	{{505, 657, 573}, {494, 191, 184}, {102, 193, 186}},
	{{506, 658, 574}, {505, 657, 573}, {103, 209, 199}},
	{{507, 659, 575}, {506, 658, 574}, {104, 24, 24}},
	{{498, 660, 576}, {507, 659, 575}, {106, 30, 30}},
	{{105, 27, 27}, {7, 29, 29}, {508, 666, 582}},
	{{340, 369, 317}, {509, 661, 577}, {508, 666, 582}},
	{{509, 661, 577}, {340, 369, 317}, {339, 371, 319}},
	{{338, 367, 315}, {334, 664, 580}, {335, 662, 578}},
	{{337, 517, 458}, {510, 663, 579}, {334, 664, 580}},
	{{510, 663, 579}, {337, 517, 458}, {336, 496, 438}},
	{{488, 388, 336}, {465, 480, 423}, {365, 482, 425}},
	{{511, 667, 583}, {365, 482, 425}, {466, 483, 426}},
	{{35, 171, 167}, {6, 649, 565}, {489, 647, 563}},
	{{35, 171, 167}, {222, 169, 165}, {512, 652, 568}},
	{{101, 654, 570}, {512, 652, 568}, {222, 169, 165}},
	{{101, 654, 570}, {230, 167, 163}, {229, 165, 161}},
	{{126, 46, 46}, {100, 48, 48}, {229, 165, 161}},
	{{228, 163, 159}, {227, 162, 157}, {127, 49, 49}},
	{{227, 160, 157}, {226, 158, 155}, {150, 97, 96}},
	{{226, 158, 155}, {225, 156, 153}, {153, 96, 95}},
	{{225, 156, 153}, {224, 153, 150}, {158, 102, 101}},
	{{224, 153, 150}, {223, 151, 148}, {157, 99, 98}},
	{{513, 100, 99}, {157, 99, 98}, {223, 151, 148}},
	{{513, 100, 99}, {34, 465, 409}, {459, 464, 408}},
	{{460, 467, 411}, {515, 428, 373}, {514, 426, 371}},
	{{461, 471, 415}, {516, 424, 369}, {515, 428, 373}},
	{{462, 473, 417}, {517, 425, 370}, {516, 424, 369}},
	{{463, 668, 419}, {518, 417, 338}, {517, 425, 370}},
	{{464, 478, 421}, {519, 387, 335}, {518, 390, 338}},
	{{519, 387, 335}, {464, 478, 421}, {465, 480, 423}},
	{{181, 143, 140}, {29, 141, 138}, {30, 669, 584}},
	{{418, 456, 400}, {417, 671, 586}, {30, 669, 584}},
	{{421, 458, 402}, {420, 672, 587}, {417, 671, 586}},
	{{423, 461, 405}, {426, 673, 588}, {420, 672, 587}},
	{{425, 463, 407}, {427, 676, 463}, {441, 674, 589}},
	{{428, 675, 460}, {440, 714, 590}, {441, 674, 589}},
	{{429, 677, 462}, {439, 681, 591}, {440, 678, 590}},
	{{430, 680, 472}, {438, 683, 593}, {439, 681, 591}},
	{{430, 680, 472}, {431, 684, 473}, {437, 682, 592}},
	{{431, 684, 473}, {432, 686, 470}, {436, 685, 594}},
	{{432, 686, 470}, {433, 688, 468}, {435, 687, 595}},
	{{433, 688, 468}, {434, 690, 466}, {408, 689, 596}},
	{{434, 690, 466}, {407, 451, 395}, {409, 691, 597}},
	{{21, 127, 125}, {22, 693, 599}, {409, 691, 597}},
	{{21, 127, 125}, {171, 129, 127}, {173, 692, 598}},
	{{197, 694, 224}, {172, 696, 600}, {173, 692, 598}},
	{{196, 695, 226}, {198, 698, 601}, {172, 696, 600}},
	{{195, 697, 228}, {199, 700, 602}, {198, 698, 601}},
	{{194, 699, 230}, {200, 702, 603}, {199, 700, 602}},
	{{193, 701, 231}, {201, 704, 605}, {200, 702, 603}},
	{{193, 701, 231}, {192, 705, 233}, {202, 703, 604}},
	{{192, 705, 233}, {191, 775, 218}, {203, 706, 606}},
	{{191, 707, 218}, {190, 711, 221}, {204, 708, 607}},
	{{189, 710, 223}, {188, 712, 608}, {204, 708, 607}},
	{{186, 148, 145}, {184, 145, 142}, {183, 713, 609}},
	{{184, 145, 142}, {181, 143, 140}, {182, 670, 585}},
	{{426, 673, 588}, {406, 447, 391}, {419, 445, 389}},
	{{441, 674, 589}, {404, 449, 393}, {406, 447, 391}},
	{{440, 714, 590}, {403, 441, 386}, {404, 449, 393}},
	{{439, 681, 591}, {402, 439, 384}, {403, 715, 386}},
	{{438, 683, 593}, {401, 435, 380}, {402, 439, 384}},
	{{437, 682, 592}, {436, 685, 594}, {400, 433, 378}},
	{{435, 687, 595}, {408, 689, 596}, {399, 430, 375}},
	{{409, 691, 597}, {22, 693, 599}, {19, 431, 376}},
	{{173, 692, 598}, {162, 106, 105}, {19, 431, 376}},
	{{198, 698, 601}, {163, 108, 107}, {162, 106, 105}},
	{{200, 702, 603}, {164, 110, 109}, {163, 108, 107}},
	{{201, 704, 605}, {202, 703, 604}, {165, 113, 112}},
	{{202, 703, 604}, {203, 706, 606}, {166, 115, 114}},
	{{203, 709, 606}, {204, 708, 607}, {167, 118, 116}},
	{{204, 708, 607}, {188, 712, 608}, {170, 125, 123}},
	{{188, 712, 608}, {183, 713, 609}, {169, 123, 121}},
	{{183, 713, 609}, {182, 670, 585}, {168, 120, 118}},
	{{182, 670, 585}, {30, 669, 584}, {20, 121, 119}},
	{{417, 671, 586}, {405, 443, 387}, {20, 121, 119}},
	{{420, 672, 587}, {419, 445, 389}, {405, 443, 387}},
	{{355, 502, 444}, {367, 770, 491}, {317, 716, 445}},
	{{551, 233, 211}, {550, 235, 213}, {570, 717, 610}},
	{{552, 234, 212}, {551, 233, 211}, {571, 718, 611}},
	{{552, 234, 212}, {572, 719, 612}, {573, 720, 613}},
	{{553, 721, 210}, {573, 776, 613}, {574, 722, 614}},
	{{554, 229, 208}, {574, 722, 614}, {575, 723, 615}},
	{{555, 226, 207}, {575, 723, 615}, {576, 724, 616}},
	{{556, 224, 206}, {576, 724, 616}, {577, 725, 617}},
	{{557, 223, 205}, {577, 725, 617}, {578, 726, 618}},
	{{558, 221, 204}, {578, 726, 618}, {579, 727, 619}},
	{{559, 219, 203}, {579, 727, 619}, {580, 728, 620}},
	{{581, 729, 621}, {561, 215, 201}, {560, 217, 202}},
	{{561, 215, 201}, {581, 729, 621}, {582, 730, 622}},
	{{563, 244, 217}, {562, 212, 200}, {582, 730, 622}},
	{{564, 242, 216}, {563, 244, 217}, {583, 731, 623}},
	{{565, 240, 215}, {564, 242, 216}, {567, 732, 624}},
	{{566, 238, 214}, {565, 240, 215}, {568, 733, 625}},
	{{550, 235, 213}, {566, 238, 214}, {569, 734, 626}},
	{{568, 733, 625}, {567, 732, 624}, {88, 588, 506}},
	{{569, 734, 626}, {568, 733, 625}, {89, 591, 509}},
	{{570, 717, 610}, {569, 734, 626}, {90, 593, 511}},
	{{571, 718, 611}, {570, 717, 610}, {83, 595, 513}},
	{{572, 719, 612}, {571, 718, 611}, {91, 597, 515}},
	{{572, 719, 612}, {92, 599, 517}, {93, 601, 519}},
	{{574, 722, 614}, {573, 776, 613}, {93, 603, 519}},
	{{95, 608, 525}, {576, 724, 616}, {575, 723, 615}},
	{{576, 724, 616}, {95, 608, 525}, {96, 610, 527}},
	{{578, 726, 618}, {96, 610, 527}, {97, 612, 529}},
	{{579, 727, 619}, {97, 612, 529}, {84, 613, 530}},
	{{580, 728, 620}, {84, 613, 530}, {98, 584, 502}},
	{{581, 729, 621}, {98, 584, 502}, {99, 587, 505}},
	{{583, 731, 623}, {582, 730, 622}, {99, 587, 505}},
	{{567, 732, 624}, {583, 731, 623}, {87, 589, 507}},
	{{585, 365, 313}, {584, 364, 312}, {295, 735, 330}},
	{{586, 639, 555}, {585, 365, 313}, {296, 736, 558}},
	{{587, 641, 557}, {586, 639, 555}, {297, 737, 581}},
	{{588, 614, 531}, {587, 641, 557}, {298, 738, 436}},
	{{589, 617, 534}, {588, 614, 531}, {299, 739, 439}},
	{{590, 741, 627}, {589, 617, 534}, {300, 740, 441}},
	{{591, 619, 536}, {590, 741, 627}, {301, 742, 443}},
	{{286, 744, 447}, {592, 621, 538}, {591, 619, 536}},
	{{287, 745, 449}, {593, 623, 540}, {592, 621, 538}},
	{{288, 746, 451}, {594, 625, 542}, {593, 623, 540}},
	{{289, 747, 453}, {595, 627, 544}, {594, 625, 542}},
	{{595, 627, 544}, {289, 747, 453}, {290, 748, 455}},
	{{291, 749, 368}, {597, 361, 309}, {596, 629, 546}},
	{{292, 750, 366}, {598, 630, 547}, {597, 361, 309}},
	{{599, 751, 550}, {598, 630, 547}, {292, 750, 366}},
	{{600, 636, 552}, {599, 633, 550}, {293, 753, 333}},
	{{584, 364, 312}, {600, 636, 552}, {294, 754, 331}},
	{{332, 355, 303}, {302, 358, 306}, {602, 618, 535}},
	{{302, 358, 306}, {331, 354, 302}, {603, 615, 532}},
	{{331, 354, 302}, {330, 352, 300}, {604, 616, 533}},
	{{330, 352, 300}, {329, 350, 298}, {605, 640, 556}},
	{{329, 350, 298}, {328, 348, 296}, {607, 363, 311}},
	{{608, 637, 553}, {607, 363, 311}, {328, 348, 296}},
	{{326, 345, 291}, {610, 635, 549}, {609, 634, 551}},
	{{325, 340, 289}, {611, 631, 548}, {610, 632, 549}},
	{{324, 338, 287}, {612, 362, 310}, {611, 631, 548}},
	{{612, 362, 310}, {324, 338, 287}, {323, 336, 285}},
	{{322, 334, 283}, {614, 628, 545}, {613, 360, 308}},
	{{321, 332, 281}, {615, 626, 543}, {614, 628, 545}},
	{{320, 330, 279}, {616, 624, 541}, {615, 626, 543}},
	{{319, 356, 304}, {617, 622, 539}, {616, 624, 541}},
	{{332, 355, 303}, {601, 620, 537}, {617, 622, 539}},
	{{73, 85, 85}, {74, 758, 209}, {152, 93, 92}},
	{{154, 104, 103}, {146, 83, 83}, {152, 93, 92}},
	{{147, 207, 198}, {146, 83, 83}, {154, 104, 103}},
	{{393, 755, 628}, {385, 422, 367}, {388, 518, 459}},
	{{393, 755, 628}, {391, 416, 363}, {392, 756, 629}},
	{{392, 756, 629}, {391, 416, 363}, {358, 418, 364}},
	{{358, 418, 364}, {359, 767, 332}, {633, 419, 365}},
};

void drawBody() {
	glBegin(GL_TRIANGLES);
	size_t numFaces = sizeof(bodyIndices) / sizeof(bodyIndices[0]);
	for (size_t i = 0; i < numFaces; i++) {
		for (int j = 0; j < 3; j++) {
			GLuint vIndex = bodyIndices[i][j][0];
			GLuint vtIndex = bodyIndices[i][j][1];
			GLuint vnIndex = bodyIndices[i][j][2];

			if (vnIndex < sizeof(bodyNormals) / sizeof(bodyNormals[0]))
				glNormal3fv(bodyNormals[vnIndex]);

			if (vtIndex < sizeof(bodyTexCoords) / sizeof(bodyTexCoords[0]))
				glTexCoord2fv(bodyTexCoords[vtIndex]);

			glVertex3fv(bodyVertices[vIndex]);
		}
	}
	glEnd();
}

void head() {
	glPushMatrix();
	glTranslatef(.02f, .45f, .2f);
	glRotatef(-6, 0, 0, 1);
	glRotatef(-65, 0, 1, 0);

	glColor3f(0.55f, 0.27f, 0.07f);
	drawHair();

	glColor3f(0.36f, 0.25f, 0.20f);
	drawHairDown();

	glColor3f(1.0f, 0.84f, 0.0f);
	drawJinguquan();

	glColor3f(1.0f, 0.87f, 0.77f);
	drawFace();
	drawEar();
	glPopMatrix();

	// Left Eye
	glPushMatrix();
	glTranslatef(-.08, .3, .145);
	drawEye();
	glPopMatrix();

	// Right Eye
	glPushMatrix();
	glTranslatef(.07, .3, .145);
	drawEye();
	glPopMatrix();

	// Mouth
	glPushMatrix();
	glTranslatef(-.005, .32, .005);
	drawMouthLine();
	glPopMatrix();

	// Nose
	drawNose();
}




void rightUpperArm() {
	glPushMatrix();
	glTranslatef(0.25f, 0.02f, 0.0f);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[currentTexIndex - 2]);
	glColor3f(1.0f, 1.0f, 1.0f);
	
	drawUpperArm();
	glDisable(GL_TEXTURE_2D);
	glPopMatrix();
	glColor3f(1.0f, 0.87f, 0.77f);
}

void rightHandFingers() {
	int mirror = -1;
	// Thumb
	glPushMatrix();
	glTranslatef(0.30f * mirror, -0.14f, -0.74f);
	glRotatef(RThumbBaseAngle, 1, 0, 1);
	glTranslatef(-0.30f * mirror, 0.14f, 0.74f);

	drawThumbDown(mirror);

	glPushMatrix();
	glTranslatef(0.33f * mirror, -0.15f, -0.78f);
	glRotatef(RThumbTipAngle, 1, 0, 1);
	glTranslatef(-0.33f * mirror, 0.15f, 0.78f);

	drawThumbUp(mirror);
	glPopMatrix();
	glPopMatrix();

	// ShiZhi
	glPushMatrix();
	glTranslatef(0.28f * mirror, -0.14f, -0.74f);
	glRotatef(RShiZhiBaseAngle, 1, 0, 0);
	glTranslatef(-0.28f * mirror, 0.14f, 0.74f);

	drawShiZhiDown(mirror);

	glPushMatrix();
	glTranslatef(0.30f * mirror, -0.15f, -0.77f);
	glRotatef(RShiZhiMiddleAngle, 1, 0, 0);
	glTranslatef(-0.30f * mirror, 0.15f, 0.77f);

	drawShiZhiMiddle(mirror);

	glPushMatrix();
	glTranslatef(0.32f * mirror, -0.16f, -0.79f);
	glRotatef(RShiZhiTipAngle, 1, 0, 0);
	glTranslatef(-0.32f * mirror, 0.16f, 0.79f);

	drawShiZhiUp(mirror);
	glPopMatrix();
	glPopMatrix();
	glPopMatrix();

	// ZhongZhi
	glPushMatrix();

	glTranslatef(0.28f * mirror, -0.14f, -0.74f);
	glRotatef(RZhongZhiBaseAngle, 1, 0, 0);
	glTranslatef(-0.28f * mirror, 0.14f, 0.74f);

	drawZhongZhiDown(mirror);

	glPushMatrix();
	glTranslatef(0.30f * mirror, -0.15f, -0.77f);
	glRotatef(RZhongZhiMiddleAngle, 1, 0, 0);
	glTranslatef(-0.30f * mirror, 0.15f, 0.77f);

	drawZhongZhiMiddle(mirror);

	glPushMatrix();
	glTranslatef(0.32f * mirror, -0.16f, -0.79f);
	glRotatef(RZhongZhiTipAngle, 1, 0, 0);
	glTranslatef(-0.32f * mirror, 0.16f, 0.79f);

	drawZhongZhiUp(mirror);
	glPopMatrix();

	glPopMatrix();
	glPopMatrix();

	// WuMingZhi
	glPushMatrix();
	glTranslatef(0.28f * mirror, -0.14f, -0.74f);
	glRotatef(RWuMingZhiBaseAngle, 1, 0, 0);
	glTranslatef(-0.28f * mirror, 0.14f, 0.74f);

	drawWuMingZhiDown(mirror);

	glPushMatrix();
	glTranslatef(0.30f * mirror, -0.15f, -0.77f);
	glRotatef(RWuMingZhiTipAngle, 1, 0, 0);
	glTranslatef(-0.30f * mirror, 0.15f, 0.77f);

	drawWuMingZhiUp(mirror);

	glPopMatrix();
	glPopMatrix();

	// XiaoZhi
	glPushMatrix();
	glTranslatef(0.30f * mirror, -0.15f, -0.74f);
	glRotatef(RXiaoZhiBaseAngle, 1, 0, 0);
	glTranslatef(-0.30f * mirror, 0.15f, 0.74f);

	drawXiaoZhiDown(mirror);

	glPushMatrix();
	glTranslatef(0.31f * mirror, -0.16f, -0.76f);
	glRotatef(RXiaoZhiTipAngle, 1, 0, 0);
	glTranslatef(-0.31f * mirror, 0.16f, 0.76f);

	drawXiaoZhiUp(mirror);
	glPopMatrix();

	glPopMatrix();
}

void rightHand() {
	glPushMatrix();
	glTranslatef(1.82f, .21f, -.25f);
	glRotatef(80, 0, 1, 0);
	glScalef(1.5, 1.5, 1.5);
	drawPalm(-1);
	rightHandFingers();
	glPopMatrix();
}

void rightLowerArmAndHand() {
	// lower arm
	glPushMatrix();
	glTranslatef(.425f, .02f, 0.0f);
	drawLowerArm();
	glPopMatrix();

	// elbow joint
	glPushMatrix();
	glTranslatef(.35f, .02f, 0.0f);
	drawElbow();
	glPopMatrix();

	// wrist joint
	glPushMatrix();
	glTranslatef(.50f, .02f, 0.0f);
	drawWrist();
	glPopMatrix();
}

void rightArm() {
	glColor3f(1.0f, 0.87f, 0.77f);
	// shoulder joint
	glPushMatrix();
	glTranslatef(.15f, .02f, 0.0f);
	drawShoulder();
	glPopMatrix();

	// --- whole arm pivot at shoulder ---
	glPushMatrix();
	glTranslatef(.12f, .02f, 0.0f);
	glRotatef(RArmAngleY, 0, 1, 0);
	glRotatef(RArmAngleZ, 0, 0, 1);
	glTranslatef(-.15f, -.02f, 0.0f);

	// --- upper arm ---
	rightUpperArm();

	// --- elbow pivot ---
	glPushMatrix();
	glTranslatef(.35f, .02f, 0.0f);
	glRotatef(RForearmAngleY, 0, 1, 0);
	glRotatef(RForearmAngleZ, 0, 0, 1);
	glTranslatef(-.35f, -.02f, 0.0f);

	// lower arm + elbow + wrist sphere
	rightLowerArmAndHand();

	// --- wrist pivot ---
	glPushMatrix();
	glTranslatef(.50f, .02f, 0.0f);
	glRotatef(RHandAngleX, 1, 0, 0);
	glRotatef(RHandAngleZ, 0, 0, 1);
	glTranslatef(-.50f, -.02f, 0.0f);

	// palm + fingers
	rightHand();
	glPopMatrix();

	glPopMatrix();
	glPopMatrix();
}

void leftUpperArm() {
	glPushMatrix();
	glTranslatef(-0.25f, 0.02f, 0.0f);
	glRotatef(180, .0, 1.0f, .0f);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[currentTexIndex - 2]);
	glColor3f(1.0f, 1.0f, 1.0f);
	drawUpperArm();
	glDisable(GL_TEXTURE_2D);
	glPopMatrix();
	glColor3f(1.0f, 0.87f, 0.77f);
}

void leftLowerArmAndHand() {
	// lower arm
	glPushMatrix();
	glTranslatef(-.425f, .02f, 0.0f);
	glRotatef(180, 0, 1, 0);
	drawLowerArm();
	glPopMatrix();

	// elbow joint
	glPushMatrix();
	glTranslatef(-.35f, .02f, 0.0f);
	drawElbow();
	glPopMatrix();

	// wrist
	glPushMatrix();
	glTranslatef(-.50f, .02f, 0.0f);
	drawWrist();
	glPopMatrix();
}

void leftHandFingers() {
	int mirror = 1;
	// Thumb
	glPushMatrix();
	glTranslatef(0.30f * mirror, -0.14f, -0.74f);
	glRotatef(LThumbBaseAngle, -1, 0, 1);
	glTranslatef(-0.30f * mirror, 0.14f, 0.74f);

	drawThumbDown(mirror);

	glPushMatrix();
	glTranslatef(0.34f * mirror, -0.16f, -0.79f);
	glRotatef(LThumbTipAngle, -1, 0, 1);
	glTranslatef(-0.34f * mirror, 0.16f, 0.79f);

	drawThumbUp(mirror);
	glPopMatrix();

	glPopMatrix();

	// ShiZhi
	glPushMatrix();
	glTranslatef(0.28f * mirror, -0.14f, -0.74f);
	glRotatef(LShiZhiBaseAngle, -1, 0, 0);
	glTranslatef(-0.28f * mirror, 0.14f, 0.74f);

	drawShiZhiDown(mirror);

	glPushMatrix();
	glTranslatef(0.30f * mirror, -0.15f, -0.77f);
	glRotatef(LShiZhiMiddleAngle, -1, 0, 0);
	glTranslatef(-0.30f * mirror, 0.15f, 0.77f);

	drawShiZhiMiddle(mirror);

	glPushMatrix();
	glTranslatef(0.32f * mirror, -0.16f, -0.79f);
	glRotatef(LShiZhiTipAngle, -1, 0, 0);
	glTranslatef(-0.32f * mirror, 0.16f, 0.79f);

	drawShiZhiUp(mirror);
	glPopMatrix();
	glPopMatrix();
	glPopMatrix();

	// ZhongZhi
	glPushMatrix();
	glTranslatef(0.28f * mirror, -0.14f, -0.74f);
	glRotatef(LZhongZhiBaseAngle, -1, 0, 0);
	glTranslatef(-0.28f * mirror, 0.14f, 0.74f);

	drawZhongZhiDown(mirror);

	glPushMatrix();
	glTranslatef(0.30f * mirror, -0.15f, -0.77f);
	glRotatef(LZhongZhiMiddleAngle, -1, 0, 0);
	glTranslatef(-0.30f * mirror, 0.15f, 0.77f);

	drawZhongZhiMiddle(mirror);

	glPushMatrix();
	glTranslatef(0.32f * mirror, -0.16f, -0.79f);
	glRotatef(LZhongZhiTipAngle, -1, 0, 0);
	glTranslatef(-0.32f * mirror, 0.16f, 0.79f);

	drawZhongZhiUp(mirror);
	glPopMatrix();

	glPopMatrix();
	glPopMatrix();

	// WuMingZhi
	glPushMatrix();
	glTranslatef(0.28f * mirror, -0.14f, -0.74f);
	glRotatef(LWuMingZhiBaseAngle, -1, 0, 0);
	glTranslatef(-0.28f * mirror, 0.14f, 0.74f);

	drawWuMingZhiDown(mirror);

	glPushMatrix();
	glTranslatef(0.30f * mirror, -0.15f, -0.77f);
	glRotatef(LWuMingZhiTipAngle, -1, 0, 0);
	glTranslatef(-0.30f * mirror, 0.15f, 0.77f);

	drawWuMingZhiUp(mirror);

	glPopMatrix();
	glPopMatrix();

	// XiaoZhi
	glPushMatrix();
	glTranslatef(0.30f * mirror, -0.15f, -0.74f);
	glRotatef(LXiaoZhiBaseAngle, -1, 0, 0);
	glTranslatef(-0.30f * mirror, 0.15f, 0.74f);

	drawXiaoZhiDown(mirror);

	glPushMatrix();
	glTranslatef(0.31f * mirror, -0.16f, -0.76f);
	glRotatef(LXiaoZhiTipAngle, -1, 0, 0);
	glTranslatef(-0.31f * mirror, 0.16f, 0.76f);

	drawXiaoZhiUp(mirror);
	glPopMatrix();

	glPopMatrix();
}

void leftHand() {
	glPushMatrix();
	glTranslatef(-1.82f, .21f, -.25f);
	glRotatef(-80, 0, 1, 0);
	glScalef(1.5, 1.5, 1.5);
	drawPalm(1);
	leftHandFingers();

	// Hold weapon
	glPushMatrix();
	glTranslatef(0.4f, 0.04f, -0.2f);
	glRotatef(90.0f, 0, 1, 0);
	glRotatef(-20.0f, 0, 0, 1);
	weapon();
	glPopMatrix();
	glPopMatrix();
}

void leftArm() {
	glColor3f(1.0f, 0.87f, 0.77f);

	// shoulder joint sphere
	glPushMatrix();
	glTranslatef(-.15f, .02f, 0.0f);
	drawShoulder();
	glPopMatrix();

	// --- whole arm pivot at shoulder ---
	glPushMatrix();
	glTranslatef(-.12f, .02f, 0.0f);
	glRotatef(LArmAngleY, 0, 1, 0);
	glRotatef(LArmAngleZ, 0, 0, 1);
	glTranslatef(.15f, -.02f, 0.0f);

	// --- upper arm ---
	leftUpperArm();

	// --- elbow pivot ---
	glPushMatrix();
	glTranslatef(-.35f, .02f, 0.0f);
	glRotatef(LForearmAngleY, 0, 1, 0);
	glRotatef(LForearmAngleZ, 0, 0, 1);
	glTranslatef(.35f, -.02f, 0.0f);

	// lower arm + elbow + wrist sphere
	leftLowerArmAndHand();

	// --- wrist pivot ---
	glPushMatrix();
	glTranslatef(-.50f, .02f, 0.0f);
	glRotatef(LHandAngleX, 1, 0, 0);
	glRotatef(LHandAngleZ, 0, 0, 1);
	glTranslatef(.50f, -.02f, 0.0f);

	// palm + fingers
	leftHand();

	glPopMatrix();
	glPopMatrix();
	glPopMatrix();
}

void rightUpperThigh() {
	glPushMatrix();
	glTranslatef(.07f, -.525f, .0f);
	drawUpperThigh();
	glPopMatrix();
}

void rightLowerThighAndShoe() {
	// lower thigh
	glPushMatrix();
	glTranslatef(.07f, -.525f, .0f);
	drawLowerThigh();
	glPopMatrix();

	// knee joint
	glPushMatrix();
	glTranslatef(.078f, -.6f, .0f);
	drawKnee();
	glPopMatrix();

	// shoe
	glPushMatrix();
	glColor3f(0.208f, 0.247f, 0.290f);
	glTranslatef(-.725, -.615, .05);
	glRotatef(-65, 0, 1, 0);
	glScalef(2, 2, 2);
	drawShoe();
	glPopMatrix();
}

void rightLeg() {
	// hip joint sphere
	glPushMatrix();
	glTranslatef(-.01, 0, .1);
	glColor3f(1.0f, 0.87f, 0.77f);
	glPushMatrix();
	glTranslatef(.085f, -.42f, -.005f);
	drawHip();
	glPopMatrix();

	// whole leg pivot (hip)
	glPushMatrix();
	glTranslatef(.06f, -.42f, -.005f);
	glRotatef(RLegAngleX, 1, 0, 0);
	glRotatef(RLegAngleZ, 0, 0, 1);
	glTranslatef(-.06f, .42f, .005f);

	// draw upper thigh
	rightUpperThigh();

	// --- knee pivot ---
	glPushMatrix();
	glTranslatef(.07f, -.6f, .0f);
	glRotatef(RKneeAngleX, 1, 0, 0);
	glRotatef(RKneeAngleZ, 0, 0, 1);
	glTranslatef(-.07f, .6f, .0f);

	// draw lower thigh + knee + shoe
	rightLowerThighAndShoe();
	glPopMatrix();

	glPopMatrix();
	glPopMatrix();
}

void leftUpperThigh() {
	glPushMatrix();
	glTranslatef(-.07f, -.525f, .0f);
	drawUpperThigh();
	glPopMatrix();
}

void leftLowerThighAndShoe() {
	// lower thigh
	glPushMatrix();
	glTranslatef(-.07f, -.525f, .0f);
	drawLowerThigh();
	glPopMatrix();

	// knee joint
	glPushMatrix();
	glTranslatef(-.072f, -.6f, .0f);
	drawKnee();
	glPopMatrix();

	// shoe
	glPushMatrix();
	glColor3f(0.208f, 0.247f, 0.290f);
	glTranslatef(-.875, -.615, .05);
	glRotatef(-65, 0, 1, 0);
	glScalef(2, 2, 2);
	drawShoe();
	glPopMatrix();
}

void leftLeg() {
	// hip joint sphere
	glPushMatrix();
	glColor3f(1.0f, 0.87f, 0.77f);
	glTranslatef(-.01, 0, .1);
	glPushMatrix();
	glTranslatef(-.085f, -.42f, -.005f);
	drawHip();
	glPopMatrix();

	// whole leg pivot (hip)
	glPushMatrix();
	glTranslatef(-.06f, -.42f, -.005f);
	glRotatef(LLegAngleX, 1, 0, 0);
	glRotatef(LLegAngleZ, 0, 0, 1);
	glTranslatef(.06f, .42f, .005f);

	// draw upper thigh
	leftUpperThigh();

	// --- knee pivot ---
	glPushMatrix();
	glTranslatef(-.07f, -.6f, .0f);
	glRotatef(LKneeAngleX, 1, 0, 0);
	glRotatef(LKneeAngleZ, 0, 0, 1);
	glTranslatef(.07f, .6f, .0f);

	// draw lower thigh + knee + shoe
	leftLowerThighAndShoe();
	glPopMatrix();

	glPopMatrix();
	glPopMatrix();
}

void body() {
	glPushMatrix();
	glColor3f(1.0f, 0.87f, 0.77f);
	glTranslatef(.16, -1.2, -.05);
	glRotatef(-80, 0, 1, 0);
	glScalef(2, 2, 2);
	drawBody();
	glPopMatrix();
}

void drawCloth() {
	glBegin(GL_TRIANGLES);
	glNormal3f(0.183200f, 0.492300f, 0.850900f);
	glTexCoord2f(0.661497f, 0.811730f);
	glVertex3f(1.729105f, 1.239886f, 0.041409f);
	glNormal3f(0.326600f, 0.326700f, 0.886900f);
	glTexCoord2f(0.674413f, 0.722646f);
	glVertex3f(1.733428f, 1.211442f, 0.050295f);
	glNormal3f(0.096400f, 0.653200f, 0.751000f);
	glTexCoord2f(0.710469f, 0.822275f);
	glVertex3f(1.745496f, 1.243253f, 0.036376f);
	glNormal3f(-0.455200f, 0.884600f, 0.101200f);
	glTexCoord2f(0.307786f, 1.000000f);
	glVertex3f(1.610717f, 1.300000f, -0.032907f);
	glNormal3f(-0.368800f, 0.775000f, -0.513200f);
	glTexCoord2f(0.328276f, 0.994049f);
	glVertex3f(1.617575f, 1.298100f, -0.061105f);
	glNormal3f(-0.389400f, 0.799200f, -0.457900f);
	glTexCoord2f(0.288058f, 0.956952f);
	glVertex3f(1.604114f, 1.286255f, -0.069274f);
	glNormal3f(-0.455200f, 0.884600f, 0.101200f);
	glTexCoord2f(0.307786f, 1.000000f);
	glVertex3f(1.610717f, 1.300000f, -0.032907f);
	glNormal3f(-0.389400f, 0.799200f, -0.457900f);
	glTexCoord2f(0.288058f, 0.956952f);
	glVertex3f(1.604114f, 1.286255f, -0.069274f);
	glNormal3f(-0.524800f, 0.848100f, 0.072400f);
	glTexCoord2f(0.258331f, 0.969799f);
	glVertex3f(1.594164f, 1.290357f, -0.033756f);
	glNormal3f(-0.368800f, 0.775000f, -0.513200f);
	glTexCoord2f(0.328276f, 0.994049f);
	glVertex3f(1.617575f, 1.298100f, -0.061105f);
	glNormal3f(-0.198600f, 0.658000f, -0.726300f);
	glTexCoord2f(0.334060f, 0.947102f);
	glVertex3f(1.619511f, 1.283110f, -0.077817f);
	glNormal3f(-0.389400f, 0.799200f, -0.457900f);
	glTexCoord2f(0.288058f, 0.956952f);
	glVertex3f(1.604114f, 1.286255f, -0.069274f);
	glNormal3f(-0.368800f, 0.775000f, -0.513200f);
	glTexCoord2f(0.328276f, 0.994049f);
	glVertex3f(1.617575f, 1.298100f, -0.061105f);
	glNormal3f(0.000200f, 0.635900f, -0.771700f);
	glTexCoord2f(0.499999f, 0.997880f);
	glVertex3f(1.675051f, 1.299323f, -0.077935f);
	glNormal3f(-0.000100f, 0.635900f, -0.771700f);
	glTexCoord2f(0.499999f, 0.947428f);
	glVertex3f(1.675051f, 1.283214f, -0.087347f);
	glNormal3f(-0.368800f, 0.775000f, -0.513200f);
	glTexCoord2f(0.328276f, 0.994049f);
	glVertex3f(1.617575f, 1.298100f, -0.061105f);
	glNormal3f(-0.000100f, 0.635900f, -0.771700f);
	glTexCoord2f(0.499999f, 0.947428f);
	glVertex3f(1.675051f, 1.283214f, -0.087347f);
	glNormal3f(-0.198600f, 0.658000f, -0.726300f);
	glTexCoord2f(0.334060f, 0.947102f);
	glVertex3f(1.619511f, 1.283110f, -0.077817f);
	glNormal3f(-0.184400f, 0.491200f, 0.851300f);
	glTexCoord2f(0.338500f, 0.811730f);
	glVertex3f(1.620997f, 1.239886f, 0.041409f);
	glNormal3f(-0.095300f, 0.655600f, 0.749100f);
	glTexCoord2f(0.280449f, 0.824229f);
	glVertex3f(1.601567f, 1.243877f, 0.035443f);
	glNormal3f(-0.325700f, 0.326700f, 0.887300f);
	glTexCoord2f(0.324072f, 0.712229f);
	glVertex3f(1.616168f, 1.208116f, 0.051334f);
	glNormal3f(0.254400f, 0.079600f, 0.963800f);
	glTexCoord2f(0.499999f, 0.435120f);
	glVertex3f(1.675051f, 1.119636f, 0.097194f);
	glNormal3f(-0.237200f, 0.106600f, 0.965600f);
	glTexCoord2f(0.473551f, 0.388166f);
	glVertex3f(1.666199f, 1.104644f, 0.096421f);
	glNormal3f(-0.245300f, 0.039600f, 0.968600f);
	glTexCoord2f(0.399387f, 0.256505f);
	glVertex3f(1.641376f, 1.062605f, 0.094256f);
	glNormal3f(0.254400f, 0.079600f, 0.963800f);
	glTexCoord2f(0.499999f, 0.435120f);
	glVertex3f(1.675051f, 1.119636f, 0.097194f);
	glNormal3f(-0.245300f, 0.039600f, 0.968600f);
	glTexCoord2f(0.399387f, 0.256505f);
	glVertex3f(1.641376f, 1.062605f, 0.094256f);
	glNormal3f(-0.240300f, 0.081800f, 0.967200f);
	glTexCoord2f(0.454167f, 0.267279f);
	glVertex3f(1.659711f, 1.066045f, 0.099340f);
	glNormal3f(0.254400f, 0.079600f, 0.963800f);
	glTexCoord2f(0.499999f, 0.435120f);
	glVertex3f(1.675051f, 1.119636f, 0.097194f);
	glNormal3f(-0.240300f, 0.081800f, 0.967200f);
	glTexCoord2f(0.454167f, 0.267279f);
	glVertex3f(1.659711f, 1.066045f, 0.099340f);
	glNormal3f(-0.137300f, 0.103000f, 0.985200f);
	glTexCoord2f(0.499999f, 0.346299f);
	glVertex3f(1.675051f, 1.091276f, 0.099363f);
	glNormal3f(0.183200f, 0.492300f, 0.850900f);
	glTexCoord2f(0.661497f, 0.811730f);
	glVertex3f(1.729105f, 1.239886f, 0.041409f);
	glNormal3f(0.351800f, 0.163300f, 0.921700f);
	glTexCoord2f(0.559123f, 0.540076f);
	glVertex3f(1.694840f, 1.153148f, 0.087205f);
	glNormal3f(0.350600f, 0.240500f, 0.905100f);
	glTexCoord2f(0.607177f, 0.536853f);
	glVertex3f(1.710924f, 1.152119f, 0.081249f);
	glNormal3f(0.183200f, 0.492300f, 0.850900f);
	glTexCoord2f(0.661497f, 0.811730f);
	glVertex3f(1.729105f, 1.239886f, 0.041409f);
	glNormal3f(0.350600f, 0.240500f, 0.905100f);
	glTexCoord2f(0.607177f, 0.536853f);
	glVertex3f(1.710924f, 1.152119f, 0.081249f);
	glNormal3f(0.326600f, 0.326700f, 0.886900f);
	glTexCoord2f(0.674413f, 0.722646f);
	glVertex3f(1.733428f, 1.211442f, 0.050295f);
	glNormal3f(-0.175600f, -0.440100f, 0.880600f);
	glTexCoord2f(0.297284f, 0.093487f);
	glVertex3f(1.607202f, 1.010554f, 0.087251f);
	glNormal3f(-0.156300f, -0.588500f, 0.793300f);
	glTexCoord2f(0.240099f, 0.011159f);
	glVertex3f(1.588062f, 0.984267f, 0.063352f);
	glNormal3f(-0.156300f, -0.588500f, 0.793300f);
	glTexCoord2f(0.287043f, 0.009095f);
	glVertex3f(1.603774f, 0.983608f, 0.066585f);
	glNormal3f(-0.175600f, -0.440100f, 0.880600f);
	glTexCoord2f(0.297284f, 0.093487f);
	glVertex3f(1.607202f, 1.010554f, 0.087251f);
	glNormal3f(-0.156300f, -0.588500f, 0.793300f);
	glTexCoord2f(0.287043f, 0.009095f);
	glVertex3f(1.603774f, 0.983608f, 0.066585f);
	glNormal3f(-0.205800f, -0.170000f, 0.963700f);
	glTexCoord2f(0.355258f, 0.096757f);
	glVertex3f(1.626606f, 1.011598f, 0.091219f);
	glNormal3f(-0.237900f, 0.010900f, 0.971200f);
	glTexCoord2f(0.351649f, 0.171759f);
	glVertex3f(1.625398f, 1.035546f, 0.090998f);
	glNormal3f(-0.175600f, -0.440100f, 0.880600f);
	glTexCoord2f(0.297284f, 0.093487f);
	glVertex3f(1.607202f, 1.010554f, 0.087251f);
	glNormal3f(-0.205800f, -0.170000f, 0.963700f);
	glTexCoord2f(0.355258f, 0.096757f);
	glVertex3f(1.626606f, 1.011598f, 0.091219f);
	glNormal3f(-0.334000f, 0.184700f, 0.924300f);
	glTexCoord2f(0.448445f, 0.540583f);
	glVertex3f(1.657796f, 1.153310f, 0.088143f);
	glNormal3f(-0.346500f, 0.327300f, 0.879100f);
	glTexCoord2f(0.406519f, 0.643982f);
	glVertex3f(1.643763f, 1.186325f, 0.070322f);
	glNormal3f(-0.346500f, 0.327300f, 0.879100f);
	glTexCoord2f(0.387699f, 0.690400f);
	glVertex3f(1.637464f, 1.201146f, 0.062322f);
	glNormal3f(-0.334000f, 0.184700f, 0.924300f);
	glTexCoord2f(0.448445f, 0.540583f);
	glVertex3f(1.657796f, 1.153310f, 0.088143f);
	glNormal3f(-0.346500f, 0.327300f, 0.879100f);
	glTexCoord2f(0.387699f, 0.690400f);
	glVertex3f(1.637464f, 1.201146f, 0.062322f);
	glNormal3f(-0.184400f, 0.491200f, 0.851300f);
	glTexCoord2f(0.338500f, 0.811730f);
	glVertex3f(1.620997f, 1.239886f, 0.041409f);
	glNormal3f(-0.334000f, 0.184700f, 0.924300f);
	glTexCoord2f(0.448445f, 0.540583f);
	glVertex3f(1.657796f, 1.153310f, 0.088143f);
	glNormal3f(-0.184400f, 0.491200f, 0.851300f);
	glTexCoord2f(0.338500f, 0.811730f);
	glVertex3f(1.620997f, 1.239886f, 0.041409f);
	glNormal3f(-0.325700f, 0.326700f, 0.887300f);
	glTexCoord2f(0.324072f, 0.712229f);
	glVertex3f(1.616168f, 1.208116f, 0.051334f);
	glNormal3f(-0.334000f, 0.184700f, 0.924300f);
	glTexCoord2f(0.448445f, 0.540583f);
	glVertex3f(1.657796f, 1.153310f, 0.088143f);
	glNormal3f(-0.325700f, 0.326700f, 0.887300f);
	glTexCoord2f(0.324072f, 0.712229f);
	glVertex3f(1.616168f, 1.208116f, 0.051334f);
	glNormal3f(-0.340800f, 0.251700f, 0.905800f);
	glTexCoord2f(0.392396f, 0.536825f);
	glVertex3f(1.639036f, 1.152110f, 0.081196f);
	glNormal3f(-0.184400f, 0.491200f, 0.851300f);
	glTexCoord2f(0.338500f, 0.811730f);
	glVertex3f(1.620997f, 1.239886f, 0.041409f);
	glNormal3f(-0.034800f, 0.774700f, 0.631400f);
	glTexCoord2f(0.321306f, 0.917124f);
	glVertex3f(1.615242f, 1.273538f, -0.000193f);
	glNormal3f(-0.455200f, 0.884600f, 0.101200f);
	glTexCoord2f(0.307786f, 1.000000f);
	glVertex3f(1.610717f, 1.300000f, -0.032907f);
	glNormal3f(-0.184400f, 0.491200f, 0.851300f);
	glTexCoord2f(0.338500f, 0.811730f);
	glVertex3f(1.620997f, 1.239886f, 0.041409f);
	glNormal3f(-0.455200f, 0.884600f, 0.101200f);
	glTexCoord2f(0.307786f, 1.000000f);
	glVertex3f(1.610717f, 1.300000f, -0.032907f);
	glNormal3f(-0.134100f, 0.803200f, 0.580400f);
	glTexCoord2f(0.261922f, 0.946169f);
	glVertex3f(1.595366f, 1.282812f, -0.012666f);
	glNormal3f(-0.184400f, 0.491200f, 0.851300f);
	glTexCoord2f(0.338500f, 0.811730f);
	glVertex3f(1.620997f, 1.239886f, 0.041409f);
	glNormal3f(-0.134100f, 0.803200f, 0.580400f);
	glTexCoord2f(0.261922f, 0.946169f);
	glVertex3f(1.595366f, 1.282812f, -0.012666f);
	glNormal3f(-0.095300f, 0.655600f, 0.749100f);
	glTexCoord2f(0.280449f, 0.824229f);
	glVertex3f(1.601567f, 1.243877f, 0.035443f);
	glNormal3f(-0.137300f, 0.103000f, 0.985200f);
	glTexCoord2f(0.499999f, 0.346299f);
	glVertex3f(1.675051f, 1.091276f, 0.099363f);
	glNormal3f(0.350600f, 0.240500f, 0.905100f);
	glTexCoord2f(0.607177f, 0.536853f);
	glVertex3f(1.710924f, 1.152119f, 0.081249f);
	glNormal3f(0.351800f, 0.163300f, 0.921700f);
	glTexCoord2f(0.559123f, 0.540076f);
	glVertex3f(1.694840f, 1.153148f, 0.087205f);
	glNormal3f(-0.137300f, 0.103000f, 0.985200f);
	glTexCoord2f(0.499999f, 0.346299f);
	glVertex3f(1.675051f, 1.091276f, 0.099363f);
	glNormal3f(0.351800f, 0.163300f, 0.921700f);
	glTexCoord2f(0.559123f, 0.540076f);
	glVertex3f(1.694840f, 1.153148f, 0.087205f);
	glNormal3f(0.254400f, 0.079600f, 0.963800f);
	glTexCoord2f(0.499999f, 0.435120f);
	glVertex3f(1.675051f, 1.119636f, 0.097194f);
	glNormal3f(0.131300f, 0.802600f, 0.581900f);
	glTexCoord2f(0.730277f, 0.955324f);
	glVertex3f(1.752126f, 1.285735f, -0.016108f);
	glNormal3f(0.526000f, 0.847300f, 0.073400f);
	glTexCoord2f(0.732154f, 0.975606f);
	glVertex3f(1.752754f, 1.292211f, -0.033593f);
	glNormal3f(0.456600f, 0.883600f, 0.103700f);
	glTexCoord2f(0.692211f, 1.000000f);
	glVertex3f(1.739385f, 1.300000f, -0.032907f);
	glNormal3f(-0.240300f, 0.081800f, 0.967200f);
	glTexCoord2f(0.454167f, 0.267279f);
	glVertex3f(1.659711f, 1.066045f, 0.099340f);
	glNormal3f(-0.245300f, 0.039600f, 0.968600f);
	glTexCoord2f(0.399387f, 0.256505f);
	glVertex3f(1.641376f, 1.062605f, 0.094256f);
	glNormal3f(-0.237900f, 0.010900f, 0.971200f);
	glTexCoord2f(0.351649f, 0.171759f);
	glVertex3f(1.625398f, 1.035546f, 0.090998f);
	glNormal3f(-0.240300f, 0.081800f, 0.967200f);
	glTexCoord2f(0.454167f, 0.267279f);
	glVertex3f(1.659711f, 1.066045f, 0.099340f);
	glNormal3f(-0.237900f, 0.010900f, 0.971200f);
	glTexCoord2f(0.351649f, 0.171759f);
	glVertex3f(1.625398f, 1.035546f, 0.090998f);
	glNormal3f(-0.205800f, -0.170000f, 0.963700f);
	glTexCoord2f(0.355258f, 0.096757f);
	glVertex3f(1.626606f, 1.011598f, 0.091219f);
	glNormal3f(0.096400f, 0.653200f, 0.751000f);
	glTexCoord2f(0.710469f, 0.822275f);
	glVertex3f(1.745496f, 1.243253f, 0.036376f);
	glNormal3f(0.131300f, 0.802600f, 0.581900f);
	glTexCoord2f(0.730277f, 0.955324f);
	glVertex3f(1.752126f, 1.285735f, -0.016108f);
	glNormal3f(0.456600f, 0.883600f, 0.103700f);
	glTexCoord2f(0.692211f, 1.000000f);
	glVertex3f(1.739385f, 1.300000f, -0.032907f);
	glNormal3f(0.096400f, 0.653200f, 0.751000f);
	glTexCoord2f(0.710469f, 0.822275f);
	glVertex3f(1.745496f, 1.243253f, 0.036376f);
	glNormal3f(0.456600f, 0.883600f, 0.103700f);
	glTexCoord2f(0.692211f, 1.000000f);
	glVertex3f(1.739385f, 1.300000f, -0.032907f);
	glNormal3f(0.034800f, 0.774700f, 0.631400f);
	glTexCoord2f(0.679671f, 0.923131f);
	glVertex3f(1.735188f, 1.275456f, -0.002564f);
	glNormal3f(0.096400f, 0.653200f, 0.751000f);
	glTexCoord2f(0.710469f, 0.822275f);
	glVertex3f(1.745496f, 1.243253f, 0.036376f);
	glNormal3f(0.034800f, 0.774700f, 0.631400f);
	glTexCoord2f(0.679671f, 0.923131f);
	glVertex3f(1.735188f, 1.275456f, -0.002564f);
	glNormal3f(0.183200f, 0.492300f, 0.850900f);
	glTexCoord2f(0.661497f, 0.811730f);
	glVertex3f(1.729105f, 1.239886f, 0.041409f);
	glNormal3f(-0.524800f, 0.848100f, 0.072400f);
	glTexCoord2f(0.258331f, 0.969799f);
	glVertex3f(1.594164f, 1.290357f, -0.033756f);
	glNormal3f(-0.134100f, 0.803200f, 0.580400f);
	glTexCoord2f(0.261922f, 0.946169f);
	glVertex3f(1.595366f, 1.282812f, -0.012666f);
	glNormal3f(-0.455200f, 0.884600f, 0.101200f);
	glTexCoord2f(0.307786f, 1.000000f);
	glVertex3f(1.610717f, 1.300000f, -0.032907f);
	glNormal3f(-0.340800f, 0.251700f, 0.905800f);
	glTexCoord2f(0.392396f, 0.536825f);
	glVertex3f(1.639036f, 1.152110f, 0.081196f);
	glNormal3f(-0.323900f, 0.104000f, 0.940400f);
	glTexCoord2f(0.473551f, 0.388166f);
	glVertex3f(1.666199f, 1.104644f, 0.096421f);
	glNormal3f(-0.323900f, 0.104000f, 0.940400f);
	glTexCoord2f(0.499999f, 0.435120f);
	glVertex3f(1.675051f, 1.119636f, 0.097194f);
	glNormal3f(-0.340800f, 0.251700f, 0.905800f);
	glTexCoord2f(0.392396f, 0.536825f);
	glVertex3f(1.639036f, 1.152110f, 0.081196f);
	glNormal3f(-0.323900f, 0.104000f, 0.940400f);
	glTexCoord2f(0.499999f, 0.435120f);
	glVertex3f(1.675051f, 1.119636f, 0.097194f);
	glNormal3f(-0.334000f, 0.184700f, 0.924300f);
	glTexCoord2f(0.448445f, 0.540583f);
	glVertex3f(1.657796f, 1.153310f, 0.088143f);
	glNormal3f(0.526000f, 0.847300f, 0.073400f);
	glTexCoord2f(0.732154f, 0.975606f);
	glVertex3f(1.752754f, 1.292211f, -0.033593f);
	glNormal3f(0.381400f, 0.795700f, -0.470500f);
	glTexCoord2f(0.706498f, 0.961976f);
	glVertex3f(1.744167f, 1.287859f, -0.068169f);
	glNormal3f(0.370700f, 0.775000f, -0.511800f);
	glTexCoord2f(0.671724f, 0.994049f);
	glVertex3f(1.732528f, 1.298100f, -0.061105f);
	glNormal3f(0.526000f, 0.847300f, 0.073400f);
	glTexCoord2f(0.732154f, 0.975606f);
	glVertex3f(1.752754f, 1.292211f, -0.033593f);
	glNormal3f(0.370700f, 0.775000f, -0.511800f);
	glTexCoord2f(0.671724f, 0.994049f);
	glVertex3f(1.732528f, 1.298100f, -0.061105f);
	glNormal3f(0.456600f, 0.883600f, 0.103700f);
	glTexCoord2f(0.692211f, 1.000000f);
	glVertex3f(1.739385f, 1.300000f, -0.032907f);
	glNormal3f(0.381400f, 0.795700f, -0.470500f);
	glTexCoord2f(0.706498f, 0.961976f);
	glVertex3f(1.744167f, 1.287859f, -0.068169f);
	glNormal3f(0.197600f, 0.654500f, -0.729800f);
	glTexCoord2f(0.666017f, 0.947754f);
	glVertex3f(1.730618f, 1.283318f, -0.077585f);
	glNormal3f(0.370700f, 0.775000f, -0.511800f);
	glTexCoord2f(0.671724f, 0.994049f);
	glVertex3f(1.732528f, 1.298100f, -0.061105f);
	glNormal3f(0.197600f, 0.654500f, -0.729800f);
	glTexCoord2f(0.666017f, 0.947754f);
	glVertex3f(1.730618f, 1.283318f, -0.077585f);
	glNormal3f(-0.000100f, 0.635900f, -0.771700f);
	glTexCoord2f(0.499999f, 0.947428f);
	glVertex3f(1.675051f, 1.283214f, -0.087347f);
	glNormal3f(0.000200f, 0.635900f, -0.771700f);
	glTexCoord2f(0.499999f, 0.997880f);
	glVertex3f(1.675051f, 1.299323f, -0.077935f);
	glNormal3f(0.197600f, 0.654500f, -0.729800f);
	glTexCoord2f(0.666017f, 0.947754f);
	glVertex3f(1.730618f, 1.283318f, -0.077585f);
	glNormal3f(0.000200f, 0.635900f, -0.771700f);
	glTexCoord2f(0.499999f, 0.997880f);
	glVertex3f(1.675051f, 1.299323f, -0.077935f);
	glNormal3f(0.370700f, 0.775000f, -0.511800f);
	glTexCoord2f(0.671724f, 0.994049f);
	glVertex3f(1.732528f, 1.298100f, -0.061105f);
	glNormal3f(0.180900f, -0.312400f, 0.932600f);
	glTexCoord2f(0.644739f, 0.096757f);
	glVertex3f(1.723496f, 1.011598f, 0.091219f);
	glNormal3f(0.248900f, 0.079100f, 0.965300f);
	glTexCoord2f(0.651942f, 0.246408f);
	glVertex3f(1.725907f, 1.059381f, 0.092151f);
	glNormal3f(0.014800f, 0.070300f, 0.997400f);
	glTexCoord2f(0.499999f, 0.276295f);
	glVertex3f(1.675051f, 1.068924f, 0.102446f);
	glNormal3f(0.180900f, -0.312400f, 0.932600f);
	glTexCoord2f(0.644739f, 0.096757f);
	glVertex3f(1.723496f, 1.011598f, 0.091219f);
	glNormal3f(0.014800f, 0.070300f, 0.997400f);
	glTexCoord2f(0.499999f, 0.276295f);
	glVertex3f(1.675051f, 1.068924f, 0.102446f);
	glNormal3f(-0.000500f, -0.289500f, 0.957200f);
	glTexCoord2f(0.499999f, 0.106237f);
	glVertex3f(1.675051f, 1.014625f, 0.101141f);
	glNormal3f(0.248900f, 0.079100f, 0.965300f);
	glTexCoord2f(0.651942f, 0.246408f);
	glVertex3f(1.725907f, 1.059381f, 0.092151f);
	glNormal3f(0.309100f, 0.244700f, 0.919000f);
	glTexCoord2f(0.702276f, 0.530476f);
	glVertex3f(1.742754f, 1.150083f, 0.069463f);
	glNormal3f(0.301000f, 0.216600f, 0.928700f);
	glTexCoord2f(0.607177f, 0.536853f);
	glVertex3f(1.710924f, 1.152119f, 0.081249f);
	glNormal3f(0.248900f, 0.079100f, 0.965300f);
	glTexCoord2f(0.651942f, 0.246408f);
	glVertex3f(1.725907f, 1.059381f, 0.092151f);
	glNormal3f(0.301000f, 0.216600f, 0.928700f);
	glTexCoord2f(0.607177f, 0.536853f);
	glVertex3f(1.710924f, 1.152119f, 0.081249f);
	glNormal3f(0.189500f, 0.152800f, 0.969900f);
	glTexCoord2f(0.499999f, 0.346299f);
	glVertex3f(1.675051f, 1.091276f, 0.099363f);
	glNormal3f(0.248900f, 0.079100f, 0.965300f);
	glTexCoord2f(0.651942f, 0.246408f);
	glVertex3f(1.725907f, 1.059381f, 0.092151f);
	glNormal3f(0.189500f, 0.152800f, 0.969900f);
	glTexCoord2f(0.499999f, 0.346299f);
	glVertex3f(1.675051f, 1.091276f, 0.099363f);
	glNormal3f(0.014800f, 0.070300f, 0.997400f);
	glTexCoord2f(0.499999f, 0.276295f);
	glVertex3f(1.675051f, 1.068924f, 0.102446f);
	glNormal3f(-0.311100f, 0.639000f, 0.703500f);
	glTexCoord2f(0.177002f, 0.846500f);
	glVertex3f(1.566943f, 1.250988f, 0.024812f);
	glNormal3f(-0.407800f, 0.825000f, 0.391300f);
	glTexCoord2f(0.261922f, 0.946169f);
	glVertex3f(1.595366f, 1.282812f, -0.012666f);
	glNormal3f(-0.519300f, 0.854600f, -0.000000f);
	glTexCoord2f(0.258331f, 0.969799f);
	glVertex3f(1.594164f, 1.290357f, -0.033756f);
	glNormal3f(-0.311100f, 0.639000f, 0.703500f);
	glTexCoord2f(0.177002f, 0.846500f);
	glVertex3f(1.566943f, 1.250988f, 0.024812f);
	glNormal3f(-0.519300f, 0.854600f, -0.000000f);
	glTexCoord2f(0.258331f, 0.969799f);
	glVertex3f(1.594164f, 1.290357f, -0.033756f);
	glNormal3f(-0.468100f, 0.883600f, 0.012200f);
	glTexCoord2f(0.138911f, 0.896867f);
	glVertex3f(1.554194f, 1.267070f, -0.035805f);
	glNormal3f(0.944600f, -0.314500f, 0.093600f);
	glTexCoord2f(0.925388f, 0.092012f);
	glVertex3f(1.817430f, 1.010083f, 0.014170f);
	glNormal3f(0.995700f, -0.084900f, 0.037000f);
	glTexCoord2f(0.930544f, 0.203767f);
	glVertex3f(1.819156f, 1.045766f, 0.007630f);
	glNormal3f(0.586300f, 0.041600f, 0.809000f);
	glTexCoord2f(0.803886f, 0.216520f);
	glVertex3f(1.776763f, 1.049838f, 0.080483f);
	glNormal3f(0.944600f, -0.314500f, 0.093600f);
	glTexCoord2f(0.925388f, 0.092012f);
	glVertex3f(1.817430f, 1.010083f, 0.014170f);
	glNormal3f(0.586300f, 0.041600f, 0.809000f);
	glTexCoord2f(0.803886f, 0.216520f);
	glVertex3f(1.776763f, 1.049838f, 0.080483f);
	glNormal3f(0.521300f, -0.322300f, 0.790200f);
	glTexCoord2f(0.790486f, 0.088542f);
	glVertex3f(1.772278f, 1.008975f, 0.081243f);
	glNormal3f(0.266300f, -0.963800f, -0.011000f);
	glTexCoord2f(0.946911f, 0.367264f);
	glVertex3f(1.824634f, 1.097970f, -0.021326f);
	glNormal3f(0.310400f, -0.093300f, -0.946000f);
	glTexCoord2f(0.806234f, 0.574035f);
	glVertex3f(1.777549f, 1.163991f, -0.104923f);
	glNormal3f(-0.064600f, 0.049900f, -0.996700f);
	glTexCoord2f(0.945776f, 0.585494f);
	glVertex3f(1.824254f, 1.167650f, -0.088363f);
	glNormal3f(0.468200f, 0.883500f, 0.012700f);
	glTexCoord2f(0.861086f, 0.896867f);
	glVertex3f(1.795908f, 1.267070f, -0.035805f);
	glNormal3f(0.310800f, 0.639100f, 0.703500f);
	glTexCoord2f(0.822998f, 0.846500f);
	glVertex3f(1.783160f, 1.250988f, 0.024812f);
	glNormal3f(0.477800f, 0.538400f, 0.694100f);
	glTexCoord2f(0.963021f, 0.769684f);
	glVertex3f(1.830026f, 1.226461f, 0.016767f);
	glNormal3f(0.468200f, 0.883500f, 0.012700f);
	glTexCoord2f(0.861086f, 0.896867f);
	glVertex3f(1.795908f, 1.267070f, -0.035805f);
	glNormal3f(0.477800f, 0.538400f, 0.694100f);
	glTexCoord2f(0.963021f, 0.769684f);
	glVertex3f(1.830026f, 1.226461f, 0.016767f);
	glNormal3f(0.610700f, 0.791400f, -0.026200f);
	glTexCoord2f(1.000000f, 0.846876f);
	glVertex3f(1.842403f, 1.251108f, -0.037606f);
	glNormal3f(0.310400f, -0.093300f, -0.946000f);
	glTexCoord2f(0.806234f, 0.574035f);
	glVertex3f(1.777549f, 1.163991f, -0.104923f);
	glNormal3f(0.692000f, -0.100800f, -0.714800f);
	glTexCoord2f(0.789410f, 0.199862f);
	glVertex3f(1.771918f, 1.044519f, -0.083498f);
	glNormal3f(0.213200f, -0.047300f, -0.975900f);
	glTexCoord2f(0.644356f, 0.204763f);
	glVertex3f(1.723368f, 1.046084f, -0.110344f);
	glNormal3f(0.310400f, -0.093300f, -0.946000f);
	glTexCoord2f(0.806234f, 0.574035f);
	glVertex3f(1.777549f, 1.163991f, -0.104923f);
	glNormal3f(0.213200f, -0.047300f, -0.975900f);
	glTexCoord2f(0.644356f, 0.204763f);
	glVertex3f(1.723368f, 1.046084f, -0.110344f);
	glNormal3f(0.187500f, -0.016300f, -0.982100f);
	glTexCoord2f(0.672584f, 0.532180f);
	glVertex3f(1.732816f, 1.150627f, -0.118719f);
	glNormal3f(0.995700f, -0.084900f, 0.037000f);
	glTexCoord2f(0.930544f, 0.203767f);
	glVertex3f(1.819156f, 1.045766f, 0.007630f);
	glNormal3f(0.266300f, -0.963800f, -0.011000f);
	glTexCoord2f(0.946911f, 0.367264f);
	glVertex3f(1.824634f, 1.097970f, -0.021326f);
	glNormal3f(0.434000f, 0.046500f, 0.899700f);
	glTexCoord2f(0.904551f, 0.516912f);
	glVertex3f(1.810456f, 1.145752f, 0.044392f);
	glNormal3f(0.995700f, -0.084900f, 0.037000f);
	glTexCoord2f(0.930544f, 0.203767f);
	glVertex3f(1.819156f, 1.045766f, 0.007630f);
	glNormal3f(0.434000f, 0.046500f, 0.899700f);
	glTexCoord2f(0.904551f, 0.516912f);
	glVertex3f(1.810456f, 1.145752f, 0.044392f);
	glNormal3f(0.586300f, 0.041600f, 0.809000f);
	glTexCoord2f(0.803886f, 0.216520f);
	glVertex3f(1.776763f, 1.049838f, 0.080483f);
	glNormal3f(0.692000f, -0.100800f, -0.714800f);
	glTexCoord2f(0.789410f, 0.199862f);
	glVertex3f(1.771918f, 1.044519f, -0.083498f);
	glNormal3f(0.310400f, -0.093300f, -0.946000f);
	glTexCoord2f(0.806234f, 0.574035f);
	glVertex3f(1.777549f, 1.163991f, -0.104923f);
	glNormal3f(0.266300f, -0.963800f, -0.011000f);
	glTexCoord2f(0.946911f, 0.367264f);
	glVertex3f(1.824634f, 1.097970f, -0.021326f);
	glNormal3f(0.692000f, -0.100800f, -0.714800f);
	glTexCoord2f(0.789410f, 0.199862f);
	glVertex3f(1.771918f, 1.044519f, -0.083498f);
	glNormal3f(0.266300f, -0.963800f, -0.011000f);
	glTexCoord2f(0.946911f, 0.367264f);
	glVertex3f(1.824634f, 1.097970f, -0.021326f);
	glNormal3f(0.995700f, -0.084900f, 0.037000f);
	glTexCoord2f(0.930544f, 0.203767f);
	glVertex3f(1.819156f, 1.045766f, 0.007630f);
	glNormal3f(0.352200f, 0.625200f, -0.696500f);
	glTexCoord2f(0.801750f, 0.874117f);
	glVertex3f(1.776048f, 1.259806f, -0.087517f);
	glNormal3f(0.468200f, 0.883500f, 0.012700f);
	glTexCoord2f(0.861086f, 0.896867f);
	glVertex3f(1.795908f, 1.267070f, -0.035805f);
	glNormal3f(0.610700f, 0.791400f, -0.026200f);
	glTexCoord2f(1.000000f, 0.846876f);
	glVertex3f(1.842403f, 1.251108f, -0.037606f);
	glNormal3f(0.352200f, 0.625200f, -0.696500f);
	glTexCoord2f(0.801750f, 0.874117f);
	glVertex3f(1.776048f, 1.259806f, -0.087517f);
	glNormal3f(0.610700f, 0.791400f, -0.026200f);
	glTexCoord2f(1.000000f, 0.846876f);
	glVertex3f(1.842403f, 1.251108f, -0.037606f);
	glNormal3f(0.356000f, 0.488200f, -0.796800f);
	glTexCoord2f(0.936436f, 0.783442f);
	glVertex3f(1.821128f, 1.230854f, -0.092623f);
	glNormal3f(0.310400f, -0.093300f, -0.946000f);
	glTexCoord2f(0.806234f, 0.574035f);
	glVertex3f(1.777549f, 1.163991f, -0.104923f);
	glNormal3f(0.352200f, 0.625200f, -0.696500f);
	glTexCoord2f(0.801750f, 0.874117f);
	glVertex3f(1.776048f, 1.259806f, -0.087517f);
	glNormal3f(0.356000f, 0.488200f, -0.796800f);
	glTexCoord2f(0.936436f, 0.783442f);
	glVertex3f(1.821128f, 1.230854f, -0.092623f);
	glNormal3f(0.310400f, -0.093300f, -0.946000f);
	glTexCoord2f(0.806234f, 0.574035f);
	glVertex3f(1.777549f, 1.163991f, -0.104923f);
	glNormal3f(0.356000f, 0.488200f, -0.796800f);
	glTexCoord2f(0.936436f, 0.783442f);
	glVertex3f(1.821128f, 1.230854f, -0.092623f);
	glNormal3f(-0.064600f, 0.049900f, -0.996700f);
	glTexCoord2f(0.945776f, 0.585494f);
	glVertex3f(1.824254f, 1.167650f, -0.088363f);
	glNormal3f(0.136200f, 0.379600f, -0.915000f);
	glTexCoord2f(0.653875f, 0.849234f);
	glVertex3f(1.726554f, 1.251861f, -0.112656f);
	glNormal3f(0.187500f, -0.016300f, -0.982100f);
	glTexCoord2f(0.672584f, 0.532180f);
	glVertex3f(1.732816f, 1.150627f, -0.118719f);
	glNormal3f(-0.000000f, -0.007400f, -1.000000f);
	glTexCoord2f(0.499999f, 0.516251f);
	glVertex3f(1.675051f, 1.145541f, -0.120403f);
	glNormal3f(0.136200f, 0.379600f, -0.915000f);
	glTexCoord2f(0.653875f, 0.849234f);
	glVertex3f(1.726554f, 1.251861f, -0.112656f);
	glNormal3f(-0.000000f, -0.007400f, -1.000000f);
	glTexCoord2f(0.499999f, 0.516251f);
	glVertex3f(1.675051f, 1.145541f, -0.120403f);
	glNormal3f(0.000100f, 0.416500f, -0.909100f);
	glTexCoord2f(0.499999f, 0.858865f);
	glVertex3f(1.675051f, 1.254936f, -0.103868f);
	glNormal3f(0.352200f, 0.625200f, -0.696500f);
	glTexCoord2f(0.801750f, 0.874117f);
	glVertex3f(1.776048f, 1.259806f, -0.087517f);
	glNormal3f(0.310400f, -0.093300f, -0.946000f);
	glTexCoord2f(0.806234f, 0.574035f);
	glVertex3f(1.777549f, 1.163991f, -0.104923f);
	glNormal3f(0.187500f, -0.016300f, -0.982100f);
	glTexCoord2f(0.672584f, 0.532180f);
	glVertex3f(1.732816f, 1.150627f, -0.118719f);
	glNormal3f(0.352200f, 0.625200f, -0.696500f);
	glTexCoord2f(0.801750f, 0.874117f);
	glVertex3f(1.776048f, 1.259806f, -0.087517f);
	glNormal3f(0.187500f, -0.016300f, -0.982100f);
	glTexCoord2f(0.672584f, 0.532180f);
	glVertex3f(1.732816f, 1.150627f, -0.118719f);
	glNormal3f(0.136200f, 0.379600f, -0.915000f);
	glTexCoord2f(0.653875f, 0.849234f);
	glVertex3f(1.726554f, 1.251861f, -0.112656f);
	glNormal3f(0.187500f, -0.016300f, -0.982100f);
	glTexCoord2f(0.672584f, 0.532180f);
	glVertex3f(1.732816f, 1.150627f, -0.118719f);
	glNormal3f(0.213200f, -0.047300f, -0.975900f);
	glTexCoord2f(0.644356f, 0.204763f);
	glVertex3f(1.723368f, 1.046084f, -0.110344f);
	glNormal3f(-0.000000f, -0.026400f, -0.999700f);
	glTexCoord2f(0.499999f, 0.211212f);
	glVertex3f(1.675051f, 1.048143f, -0.106837f);
	glNormal3f(0.187500f, -0.016300f, -0.982100f);
	glTexCoord2f(0.672584f, 0.532180f);
	glVertex3f(1.732816f, 1.150627f, -0.118719f);
	glNormal3f(-0.000000f, -0.026400f, -0.999700f);
	glTexCoord2f(0.499999f, 0.211212f);
	glVertex3f(1.675051f, 1.048143f, -0.106837f);
	glNormal3f(-0.000000f, -0.007400f, -1.000000f);
	glTexCoord2f(0.499999f, 0.516251f);
	glVertex3f(1.675051f, 1.145541f, -0.120403f);
	glNormal3f(0.310800f, 0.639100f, 0.703500f);
	glTexCoord2f(0.822998f, 0.846500f);
	glVertex3f(1.783160f, 1.250988f, 0.024812f);
	glNormal3f(0.434000f, 0.046500f, 0.899700f);
	glTexCoord2f(0.904551f, 0.516912f);
	glVertex3f(1.810456f, 1.145752f, 0.044392f);
	glNormal3f(0.477800f, 0.538400f, 0.694100f);
	glTexCoord2f(0.963021f, 0.769684f);
	glVertex3f(1.830026f, 1.226461f, 0.016767f);
	glNormal3f(0.684900f, -0.321700f, -0.653800f);
	glTexCoord2f(0.794098f, 0.081238f);
	glVertex3f(1.773487f, 1.006643f, -0.083536f);
	glNormal3f(0.692000f, -0.100800f, -0.714800f);
	glTexCoord2f(0.789410f, 0.199862f);
	glVertex3f(1.771918f, 1.044519f, -0.083498f);
	glNormal3f(0.995700f, -0.084900f, 0.037000f);
	glTexCoord2f(0.930544f, 0.203767f);
	glVertex3f(1.819156f, 1.045766f, 0.007630f);
	glNormal3f(0.684900f, -0.321700f, -0.653800f);
	glTexCoord2f(0.794098f, 0.081238f);
	glVertex3f(1.773487f, 1.006643f, -0.083536f);
	glNormal3f(0.995700f, -0.084900f, 0.037000f);
	glTexCoord2f(0.930544f, 0.203767f);
	glVertex3f(1.819156f, 1.045766f, 0.007630f);
	glNormal3f(0.944600f, -0.314500f, 0.093600f);
	glTexCoord2f(0.925388f, 0.092012f);
	glVertex3f(1.817430f, 1.010083f, 0.014170f);
	glNormal3f(-0.000000f, -0.331200f, -0.943600f);
	glTexCoord2f(0.499999f, 0.079588f);
	glVertex3f(1.675051f, 1.006116f, -0.110426f);
	glNormal3f(0.206200f, -0.321000f, -0.924400f);
	glTexCoord2f(0.639370f, 0.078927f);
	glVertex3f(1.721699f, 1.005905f, -0.111541f);
	glNormal3f(0.217800f, -0.658200f, -0.720700f);
	glTexCoord2f(0.645569f, 0.002841f);
	glVertex3f(1.723774f, 0.981611f, -0.088510f);
	glNormal3f(-0.000000f, -0.331200f, -0.943600f);
	glTexCoord2f(0.499999f, 0.079588f);
	glVertex3f(1.675051f, 1.006116f, -0.110426f);
	glNormal3f(0.217800f, -0.658200f, -0.720700f);
	glTexCoord2f(0.645569f, 0.002841f);
	glVertex3f(1.723774f, 0.981611f, -0.088510f);
	glNormal3f(-0.000000f, -0.668600f, -0.743600f);
	glTexCoord2f(0.499999f, 0.000000f);
	glVertex3f(1.675051f, 0.980704f, -0.088770f);
	glNormal3f(0.586300f, 0.041600f, 0.809000f);
	glTexCoord2f(0.803886f, 0.216520f);
	glVertex3f(1.776763f, 1.049838f, 0.080483f);
	glNormal3f(0.434000f, 0.046500f, 0.899700f);
	glTexCoord2f(0.904551f, 0.516912f);
	glVertex3f(1.810456f, 1.145752f, 0.044392f);
	glNormal3f(0.309100f, 0.244700f, 0.919000f);
	glTexCoord2f(0.702276f, 0.530476f);
	glVertex3f(1.742754f, 1.150083f, 0.069463f);
	glNormal3f(0.586300f, 0.041600f, 0.809000f);
	glTexCoord2f(0.803886f, 0.216520f);
	glVertex3f(1.776763f, 1.049838f, 0.080483f);
	glNormal3f(0.309100f, 0.244700f, 0.919000f);
	glTexCoord2f(0.702276f, 0.530476f);
	glVertex3f(1.742754f, 1.150083f, 0.069463f);
	glNormal3f(0.248900f, 0.079100f, 0.965300f);
	glTexCoord2f(0.651942f, 0.246408f);
	glVertex3f(1.725907f, 1.059381f, 0.092151f);
	glNormal3f(0.521300f, -0.322300f, 0.790200f);
	glTexCoord2f(0.790486f, 0.088542f);
	glVertex3f(1.772278f, 1.008975f, 0.081243f);
	glNormal3f(0.586300f, 0.041600f, 0.809000f);
	glTexCoord2f(0.803886f, 0.216520f);
	glVertex3f(1.776763f, 1.049838f, 0.080483f);
	glNormal3f(0.248900f, 0.079100f, 0.965300f);
	glTexCoord2f(0.651942f, 0.246408f);
	glVertex3f(1.725907f, 1.059381f, 0.092151f);
	glNormal3f(0.521300f, -0.322300f, 0.790200f);
	glTexCoord2f(0.790486f, 0.088542f);
	glVertex3f(1.772278f, 1.008975f, 0.081243f);
	glNormal3f(0.248900f, 0.079100f, 0.965300f);
	glTexCoord2f(0.651942f, 0.246408f);
	glVertex3f(1.725907f, 1.059381f, 0.092151f);
	glNormal3f(0.180900f, -0.312400f, 0.932600f);
	glTexCoord2f(0.644739f, 0.096757f);
	glVertex3f(1.723496f, 1.011598f, 0.091219f);
	glNormal3f(0.000100f, 0.416500f, -0.909100f);
	glTexCoord2f(0.499999f, 0.858865f);
	glVertex3f(1.675051f, 1.254936f, -0.103868f);
	glNormal3f(0.000200f, 0.652500f, -0.757800f);
	glTexCoord2f(0.499999f, 0.947428f);
	glVertex3f(1.675051f, 1.283214f, -0.087347f);
	glNormal3f(0.150400f, 0.694400f, -0.703700f);
	glTexCoord2f(0.666017f, 0.947754f);
	glVertex3f(1.730618f, 1.283318f, -0.077585f);
	glNormal3f(0.000100f, 0.416500f, -0.909100f);
	glTexCoord2f(0.499999f, 0.858865f);
	glVertex3f(1.675051f, 1.254936f, -0.103868f);
	glNormal3f(0.150400f, 0.694400f, -0.703700f);
	glTexCoord2f(0.666017f, 0.947754f);
	glVertex3f(1.730618f, 1.283318f, -0.077585f);
	glNormal3f(0.136200f, 0.379600f, -0.915000f);
	glTexCoord2f(0.653875f, 0.849234f);
	glVertex3f(1.726554f, 1.251861f, -0.112656f);
	glNormal3f(0.206200f, -0.321000f, -0.924400f);
	glTexCoord2f(0.639370f, 0.078927f);
	glVertex3f(1.721699f, 1.005905f, -0.111541f);
	glNormal3f(0.684900f, -0.321700f, -0.653800f);
	glTexCoord2f(0.794098f, 0.081238f);
	glVertex3f(1.773487f, 1.006643f, -0.083536f);
	glNormal3f(0.619300f, -0.616700f, -0.486000f);
	glTexCoord2f(0.771290f, 0.009512f);
	glVertex3f(1.765853f, 0.983741f, -0.066036f);
	glNormal3f(0.206200f, -0.321000f, -0.924400f);
	glTexCoord2f(0.639370f, 0.078927f);
	glVertex3f(1.721699f, 1.005905f, -0.111541f);
	glNormal3f(0.619300f, -0.616700f, -0.486000f);
	glTexCoord2f(0.771290f, 0.009512f);
	glVertex3f(1.765853f, 0.983741f, -0.066036f);
	glNormal3f(0.217800f, -0.658200f, -0.720700f);
	glTexCoord2f(0.645569f, 0.002841f);
	glVertex3f(1.723774f, 0.981611f, -0.088510f);
	glNormal3f(0.692000f, -0.100800f, -0.714800f);
	glTexCoord2f(0.789410f, 0.199862f);
	glVertex3f(1.771918f, 1.044519f, -0.083498f);
	glNormal3f(0.684900f, -0.321700f, -0.653800f);
	glTexCoord2f(0.794098f, 0.081238f);
	glVertex3f(1.773487f, 1.006643f, -0.083536f);
	glNormal3f(0.206200f, -0.321000f, -0.924400f);
	glTexCoord2f(0.639370f, 0.078927f);
	glVertex3f(1.721699f, 1.005905f, -0.111541f);
	glNormal3f(0.692000f, -0.100800f, -0.714800f);
	glTexCoord2f(0.789410f, 0.199862f);
	glVertex3f(1.771918f, 1.044519f, -0.083498f);
	glNormal3f(0.206200f, -0.321000f, -0.924400f);
	glTexCoord2f(0.639370f, 0.078927f);
	glVertex3f(1.721699f, 1.005905f, -0.111541f);
	glNormal3f(0.213200f, -0.047300f, -0.975900f);
	glTexCoord2f(0.644356f, 0.204763f);
	glVertex3f(1.723368f, 1.046084f, -0.110344f);
	glNormal3f(0.213200f, -0.047300f, -0.975900f);
	glTexCoord2f(0.644356f, 0.204763f);
	glVertex3f(1.723368f, 1.046084f, -0.110344f);
	glNormal3f(0.206200f, -0.321000f, -0.924400f);
	glTexCoord2f(0.639370f, 0.078927f);
	glVertex3f(1.721699f, 1.005905f, -0.111541f);
	glNormal3f(-0.000000f, -0.331200f, -0.943600f);
	glTexCoord2f(0.499999f, 0.079588f);
	glVertex3f(1.675051f, 1.006116f, -0.110426f);
	glNormal3f(0.213200f, -0.047300f, -0.975900f);
	glTexCoord2f(0.644356f, 0.204763f);
	glVertex3f(1.723368f, 1.046084f, -0.110344f);
	glNormal3f(-0.000000f, -0.331200f, -0.943600f);
	glTexCoord2f(0.499999f, 0.079588f);
	glVertex3f(1.675051f, 1.006116f, -0.110426f);
	glNormal3f(-0.000000f, -0.026400f, -0.999700f);
	glTexCoord2f(0.499999f, 0.211212f);
	glVertex3f(1.675051f, 1.048143f, -0.106837f);
	glNormal3f(0.521300f, -0.322300f, 0.790200f);
	glTexCoord2f(0.790486f, 0.088542f);
	glVertex3f(1.772278f, 1.008975f, 0.081243f);
	glNormal3f(0.180900f, -0.312400f, 0.932600f);
	glTexCoord2f(0.644739f, 0.096757f);
	glVertex3f(1.723496f, 1.011598f, 0.091219f);
	glNormal3f(0.145200f, -0.576900f, 0.803800f);
	glTexCoord2f(0.648724f, 0.006270f);
	glVertex3f(1.724830f, 0.982706f, 0.071010f);
	glNormal3f(0.521300f, -0.322300f, 0.790200f);
	glTexCoord2f(0.790486f, 0.088542f);
	glVertex3f(1.772278f, 1.008975f, 0.081243f);
	glNormal3f(0.145200f, -0.576900f, 0.803800f);
	glTexCoord2f(0.648724f, 0.006270f);
	glVertex3f(1.724830f, 0.982706f, 0.071010f);
	glNormal3f(0.432500f, -0.623800f, 0.651100f);
	glTexCoord2f(0.759898f, 0.011159f);
	glVertex3f(1.762040f, 0.984267f, 0.063352f);
	glNormal3f(0.684900f, -0.321700f, -0.653800f);
	glTexCoord2f(0.794098f, 0.081238f);
	glVertex3f(1.773487f, 1.006643f, -0.083536f);
	glNormal3f(0.944600f, -0.314500f, 0.093600f);
	glTexCoord2f(0.925388f, 0.092012f);
	glVertex3f(1.817430f, 1.010083f, 0.014170f);
	glNormal3f(0.772500f, -0.629100f, 0.086600f);
	glTexCoord2f(0.869419f, 0.024441f);
	glVertex3f(1.798697f, 0.988508f, 0.013574f);
	glNormal3f(0.684900f, -0.321700f, -0.653800f);
	glTexCoord2f(0.794098f, 0.081238f);
	glVertex3f(1.773487f, 1.006643f, -0.083536f);
	glNormal3f(0.772500f, -0.629100f, 0.086600f);
	glTexCoord2f(0.869419f, 0.024441f);
	glVertex3f(1.798697f, 0.988508f, 0.013574f);
	glNormal3f(0.619300f, -0.616700f, -0.486000f);
	glTexCoord2f(0.771290f, 0.009512f);
	glVertex3f(1.765853f, 0.983741f, -0.066036f);
	glNormal3f(0.944600f, -0.314500f, 0.093600f);
	glTexCoord2f(0.925388f, 0.092012f);
	glVertex3f(1.817430f, 1.010083f, 0.014170f);
	glNormal3f(0.521300f, -0.322300f, 0.790200f);
	glTexCoord2f(0.790486f, 0.088542f);
	glVertex3f(1.772278f, 1.008975f, 0.081243f);
	glNormal3f(0.432500f, -0.623800f, 0.651100f);
	glTexCoord2f(0.759898f, 0.011159f);
	glVertex3f(1.762040f, 0.984267f, 0.063352f);
	glNormal3f(0.944600f, -0.314500f, 0.093600f);
	glTexCoord2f(0.925388f, 0.092012f);
	glVertex3f(1.817430f, 1.010083f, 0.014170f);
	glNormal3f(0.432500f, -0.623800f, 0.651100f);
	glTexCoord2f(0.759898f, 0.011159f);
	glVertex3f(1.762040f, 0.984267f, 0.063352f);
	glNormal3f(0.772500f, -0.629100f, 0.086600f);
	glTexCoord2f(0.869419f, 0.024441f);
	glVertex3f(1.798697f, 0.988508f, 0.013574f);
	glNormal3f(0.180900f, -0.312400f, 0.932600f);
	glTexCoord2f(0.644739f, 0.096757f);
	glVertex3f(1.723496f, 1.011598f, 0.091219f);
	glNormal3f(-0.000500f, -0.289500f, 0.957200f);
	glTexCoord2f(0.499999f, 0.106237f);
	glVertex3f(1.675051f, 1.014625f, 0.101141f);
	glNormal3f(-0.000000f, -0.567400f, 0.823400f);
	glTexCoord2f(0.499999f, 0.003414f);
	glVertex3f(1.675051f, 0.981794f, 0.078602f);
	glNormal3f(0.180900f, -0.312400f, 0.932600f);
	glTexCoord2f(0.644739f, 0.096757f);
	glVertex3f(1.723496f, 1.011598f, 0.091219f);
	glNormal3f(-0.000000f, -0.567400f, 0.823400f);
	glTexCoord2f(0.499999f, 0.003414f);
	glVertex3f(1.675051f, 0.981794f, 0.078602f);
	glNormal3f(0.145200f, -0.576900f, 0.803800f);
	glTexCoord2f(0.648724f, 0.006270f);
	glVertex3f(1.724830f, 0.982706f, 0.071010f);
	glNormal3f(0.136200f, 0.379600f, -0.915000f);
	glTexCoord2f(0.653875f, 0.849234f);
	glVertex3f(1.726554f, 1.251861f, -0.112656f);
	glNormal3f(0.150400f, 0.694400f, -0.703700f);
	glTexCoord2f(0.666017f, 0.947754f);
	glVertex3f(1.730618f, 1.283318f, -0.077585f);
	glNormal3f(0.380400f, 0.792700f, -0.476300f);
	glTexCoord2f(0.706498f, 0.961976f);
	glVertex3f(1.744167f, 1.287859f, -0.068169f);
	glNormal3f(0.136200f, 0.379600f, -0.915000f);
	glTexCoord2f(0.653875f, 0.849234f);
	glVertex3f(1.726554f, 1.251861f, -0.112656f);
	glNormal3f(0.380400f, 0.792700f, -0.476300f);
	glTexCoord2f(0.706498f, 0.961976f);
	glVertex3f(1.744167f, 1.287859f, -0.068169f);
	glNormal3f(0.352200f, 0.625200f, -0.696500f);
	glTexCoord2f(0.801750f, 0.874117f);
	glVertex3f(1.776048f, 1.259806f, -0.087517f);
	glNormal3f(-0.167000f, -0.418100f, 0.892900f);
	glTexCoord2f(0.355258f, 0.096757f);
	glVertex3f(1.626606f, 1.011598f, 0.091219f);
	glNormal3f(-0.000500f, -0.289500f, 0.957200f);
	glTexCoord2f(0.499999f, 0.106237f);
	glVertex3f(1.675051f, 1.014625f, 0.101141f);
	glNormal3f(0.014800f, 0.070300f, 0.997400f);
	glTexCoord2f(0.499999f, 0.276295f);
	glVertex3f(1.675051f, 1.068924f, 0.102446f);
	glNormal3f(-0.167000f, -0.418100f, 0.892900f);
	glTexCoord2f(0.355258f, 0.096757f);
	glVertex3f(1.626606f, 1.011598f, 0.091219f);
	glNormal3f(0.014800f, 0.070300f, 0.997400f);
	glTexCoord2f(0.499999f, 0.276295f);
	glVertex3f(1.675051f, 1.068924f, 0.102446f);
	glNormal3f(-0.204500f, 0.018000f, 0.978700f);
	glTexCoord2f(0.454167f, 0.267279f);
	glVertex3f(1.659711f, 1.066045f, 0.099340f);
	glNormal3f(-0.252800f, 0.085600f, 0.963700f);
	glTexCoord2f(0.348055f, 0.246408f);
	glVertex3f(1.624195f, 1.059381f, 0.090778f);
	glNormal3f(-0.278000f, 0.102800f, 0.955100f);
	glTexCoord2f(0.399387f, 0.256505f);
	glVertex3f(1.641376f, 1.062605f, 0.094256f);
	glNormal3f(-0.306300f, 0.140800f, 0.941500f);
	glTexCoord2f(0.473551f, 0.388166f);
	glVertex3f(1.666199f, 1.104644f, 0.096421f);
	glNormal3f(-0.252800f, 0.085600f, 0.963700f);
	glTexCoord2f(0.348055f, 0.246408f);
	glVertex3f(1.624195f, 1.059381f, 0.090778f);
	glNormal3f(-0.306300f, 0.140800f, 0.941500f);
	glTexCoord2f(0.473551f, 0.388166f);
	glVertex3f(1.666199f, 1.104644f, 0.096421f);
	glNormal3f(-0.322000f, 0.207600f, 0.923700f);
	glTexCoord2f(0.392396f, 0.536825f);
	glVertex3f(1.639036f, 1.152110f, 0.081196f);
	glNormal3f(-0.252800f, 0.085600f, 0.963700f);
	glTexCoord2f(0.348055f, 0.246408f);
	glVertex3f(1.624195f, 1.059381f, 0.090778f);
	glNormal3f(-0.322000f, 0.207600f, 0.923700f);
	glTexCoord2f(0.392396f, 0.536825f);
	glVertex3f(1.639036f, 1.152110f, 0.081196f);
	glNormal3f(-0.313800f, 0.240900f, 0.918400f);
	glTexCoord2f(0.297724f, 0.530476f);
	glVertex3f(1.607349f, 1.150083f, 0.069463f);
	glNormal3f(0.468200f, 0.883500f, 0.012700f);
	glTexCoord2f(0.861086f, 0.896867f);
	glVertex3f(1.795908f, 1.267070f, -0.035805f);
	glNormal3f(0.352200f, 0.625200f, -0.696500f);
	glTexCoord2f(0.801750f, 0.874117f);
	glVertex3f(1.776048f, 1.259806f, -0.087517f);
	glNormal3f(0.380400f, 0.792700f, -0.476300f);
	glTexCoord2f(0.706498f, 0.961976f);
	glVertex3f(1.744167f, 1.287859f, -0.068169f);
	glNormal3f(0.468200f, 0.883500f, 0.012700f);
	glTexCoord2f(0.861086f, 0.896867f);
	glVertex3f(1.795908f, 1.267070f, -0.035805f);
	glNormal3f(0.380400f, 0.792700f, -0.476300f);
	glTexCoord2f(0.706498f, 0.961976f);
	glVertex3f(1.744167f, 1.287859f, -0.068169f);
	glNormal3f(0.519400f, 0.854500f, 0.001700f);
	glTexCoord2f(0.732154f, 0.975606f);
	glVertex3f(1.752754f, 1.292211f, -0.033593f);
	glNormal3f(0.310800f, 0.639100f, 0.703500f);
	glTexCoord2f(0.822998f, 0.846500f);
	glVertex3f(1.783160f, 1.250988f, 0.024812f);
	glNormal3f(0.468200f, 0.883500f, 0.012700f);
	glTexCoord2f(0.861086f, 0.896867f);
	glVertex3f(1.795908f, 1.267070f, -0.035805f);
	glNormal3f(0.519400f, 0.854500f, 0.001700f);
	glTexCoord2f(0.732154f, 0.975606f);
	glVertex3f(1.752754f, 1.292211f, -0.033593f);
	glNormal3f(0.310800f, 0.639100f, 0.703500f);
	glTexCoord2f(0.822998f, 0.846500f);
	glVertex3f(1.783160f, 1.250988f, 0.024812f);
	glNormal3f(0.519400f, 0.854500f, 0.001700f);
	glTexCoord2f(0.732154f, 0.975606f);
	glVertex3f(1.752754f, 1.292211f, -0.033593f);
	glNormal3f(0.408600f, 0.824900f, 0.390600f);
	glTexCoord2f(0.730277f, 0.955324f);
	glVertex3f(1.752126f, 1.285735f, -0.016108f);
	glNormal3f(-0.944600f, -0.314500f, 0.093600f);
	glTexCoord2f(0.074609f, 0.092012f);
	glVertex3f(1.532672f, 1.010083f, 0.014170f);
	glNormal3f(-0.513800f, -0.327000f, 0.793200f);
	glTexCoord2f(0.209511f, 0.088542f);
	glVertex3f(1.577824f, 1.008975f, 0.081243f);
	glNormal3f(-0.581400f, 0.045100f, 0.812400f);
	glTexCoord2f(0.196111f, 0.216520f);
	glVertex3f(1.573339f, 1.049838f, 0.080483f);
	glNormal3f(-0.944600f, -0.314500f, 0.093600f);
	glTexCoord2f(0.074609f, 0.092012f);
	glVertex3f(1.532672f, 1.010083f, 0.014170f);
	glNormal3f(-0.581400f, 0.045100f, 0.812400f);
	glTexCoord2f(0.196111f, 0.216520f);
	glVertex3f(1.573339f, 1.049838f, 0.080483f);
	glNormal3f(-0.995700f, -0.084900f, 0.037000f);
	glTexCoord2f(0.069453f, 0.203767f);
	glVertex3f(1.530946f, 1.045766f, 0.007630f);
	glNormal3f(-0.266200f, -0.963800f, -0.011000f);
	glTexCoord2f(0.053089f, 0.367264f);
	glVertex3f(1.525469f, 1.097970f, -0.021326f);
	glNormal3f(0.033500f, 0.083800f, -0.995900f);
	glTexCoord2f(0.059961f, 0.573405f);
	glVertex3f(1.527769f, 1.163790f, -0.091093f);
	glNormal3f(-0.309500f, -0.093100f, -0.946300f);
	glTexCoord2f(0.193763f, 0.574035f);
	glVertex3f(1.572553f, 1.163991f, -0.104923f);
	glNormal3f(-0.468100f, 0.883600f, 0.012200f);
	glTexCoord2f(0.138911f, 0.896867f);
	glVertex3f(1.554194f, 1.267070f, -0.035805f);
	glNormal3f(-0.610800f, 0.791400f, -0.026200f);
	glTexCoord2f(0.000000f, 0.846876f);
	glVertex3f(1.507700f, 1.251108f, -0.037606f);
	glNormal3f(-0.478000f, 0.538500f, 0.693900f);
	glTexCoord2f(0.036976f, 0.769684f);
	glVertex3f(1.520076f, 1.226461f, 0.016767f);
	glNormal3f(-0.468100f, 0.883600f, 0.012200f);
	glTexCoord2f(0.138911f, 0.896867f);
	glVertex3f(1.554194f, 1.267070f, -0.035805f);
	glNormal3f(-0.478000f, 0.538500f, 0.693900f);
	glTexCoord2f(0.036976f, 0.769684f);
	glVertex3f(1.520076f, 1.226461f, 0.016767f);
	glNormal3f(-0.311100f, 0.639000f, 0.703500f);
	glTexCoord2f(0.177002f, 0.846500f);
	glVertex3f(1.566943f, 1.250988f, 0.024812f);
	glNormal3f(-0.309500f, -0.093100f, -0.946300f);
	glTexCoord2f(0.193763f, 0.574035f);
	glVertex3f(1.572553f, 1.163991f, -0.104923f);
	glNormal3f(-0.187500f, -0.016300f, -0.982100f);
	glTexCoord2f(0.327413f, 0.532180f);
	glVertex3f(1.617286f, 1.150627f, -0.118719f);
	glNormal3f(-0.213200f, -0.047300f, -0.975900f);
	glTexCoord2f(0.355644f, 0.204763f);
	glVertex3f(1.626735f, 1.046084f, -0.110344f);
	glNormal3f(-0.309500f, -0.093100f, -0.946300f);
	glTexCoord2f(0.193763f, 0.574035f);
	glVertex3f(1.572553f, 1.163991f, -0.104923f);
	glNormal3f(-0.213200f, -0.047300f, -0.975900f);
	glTexCoord2f(0.355644f, 0.204763f);
	glVertex3f(1.626735f, 1.046084f, -0.110344f);
	glNormal3f(-0.692000f, -0.100800f, -0.714800f);
	glTexCoord2f(0.210590f, 0.199862f);
	glVertex3f(1.578185f, 1.044519f, -0.083498f);
	glNormal3f(-0.995700f, -0.084900f, 0.037000f);
	glTexCoord2f(0.069453f, 0.203767f);
	glVertex3f(1.530946f, 1.045766f, 0.007630f);
	glNormal3f(-0.581400f, 0.045100f, 0.812400f);
	glTexCoord2f(0.196111f, 0.216520f);
	glVertex3f(1.573339f, 1.049838f, 0.080483f);
	glNormal3f(-0.432100f, 0.045700f, 0.900700f);
	glTexCoord2f(0.095446f, 0.516912f);
	glVertex3f(1.539646f, 1.145752f, 0.044392f);
	glNormal3f(-0.995700f, -0.084900f, 0.037000f);
	glTexCoord2f(0.069453f, 0.203767f);
	glVertex3f(1.530946f, 1.045766f, 0.007630f);
	glNormal3f(-0.432100f, 0.045700f, 0.900700f);
	glTexCoord2f(0.095446f, 0.516912f);
	glVertex3f(1.539646f, 1.145752f, 0.044392f);
	glNormal3f(-0.266200f, -0.963800f, -0.011000f);
	glTexCoord2f(0.053089f, 0.367264f);
	glVertex3f(1.525469f, 1.097970f, -0.021326f);
	glNormal3f(-0.692000f, -0.100800f, -0.714800f);
	glTexCoord2f(0.210590f, 0.199862f);
	glVertex3f(1.578185f, 1.044519f, -0.083498f);
	glNormal3f(-0.995700f, -0.084900f, 0.037000f);
	glTexCoord2f(0.069453f, 0.203767f);
	glVertex3f(1.530946f, 1.045766f, 0.007630f);
	glNormal3f(-0.266200f, -0.963800f, -0.011000f);
	glTexCoord2f(0.053089f, 0.367264f);
	glVertex3f(1.525469f, 1.097970f, -0.021326f);
	glNormal3f(-0.692000f, -0.100800f, -0.714800f);
	glTexCoord2f(0.210590f, 0.199862f);
	glVertex3f(1.578185f, 1.044519f, -0.083498f);
	glNormal3f(-0.266200f, -0.963800f, -0.011000f);
	glTexCoord2f(0.053089f, 0.367264f);
	glVertex3f(1.525469f, 1.097970f, -0.021326f);
	glNormal3f(-0.309500f, -0.093100f, -0.946300f);
	glTexCoord2f(0.193763f, 0.574035f);
	glVertex3f(1.572553f, 1.163991f, -0.104923f);
	glNormal3f(0.310800f, 0.639100f, 0.703500f);
	glTexCoord2f(0.822998f, 0.846500f);
	glVertex3f(1.783160f, 1.250988f, 0.024812f);
	glNormal3f(0.408600f, 0.824900f, 0.390600f);
	glTexCoord2f(0.730277f, 0.955324f);
	glVertex3f(1.752126f, 1.285735f, -0.016108f);
	glNormal3f(0.219700f, 0.470400f, 0.854700f);
	glTexCoord2f(0.710469f, 0.822275f);
	glVertex3f(1.745496f, 1.243253f, 0.036376f);
	glNormal3f(-0.352000f, 0.624900f, -0.696800f);
	glTexCoord2f(0.198247f, 0.874117f);
	glVertex3f(1.574054f, 1.259806f, -0.087517f);
	glNormal3f(-0.356100f, 0.488200f, -0.796800f);
	glTexCoord2f(0.063561f, 0.783442f);
	glVertex3f(1.528974f, 1.230854f, -0.092623f);
	glNormal3f(-0.610800f, 0.791400f, -0.026200f);
	glTexCoord2f(0.000000f, 0.846876f);
	glVertex3f(1.507700f, 1.251108f, -0.037606f);
	glNormal3f(-0.352000f, 0.624900f, -0.696800f);
	glTexCoord2f(0.198247f, 0.874117f);
	glVertex3f(1.574054f, 1.259806f, -0.087517f);
	glNormal3f(-0.610800f, 0.791400f, -0.026200f);
	glTexCoord2f(0.000000f, 0.846876f);
	glVertex3f(1.507700f, 1.251108f, -0.037606f);
	glNormal3f(-0.468100f, 0.883600f, 0.012200f);
	glTexCoord2f(0.138911f, 0.896867f);
	glVertex3f(1.554194f, 1.267070f, -0.035805f);
	glNormal3f(-0.309500f, -0.093100f, -0.946300f);
	glTexCoord2f(0.193763f, 0.574035f);
	glVertex3f(1.572553f, 1.163991f, -0.104923f);
	glNormal3f(-0.356100f, 0.488200f, -0.796800f);
	glTexCoord2f(0.063561f, 0.783442f);
	glVertex3f(1.528974f, 1.230854f, -0.092623f);
	glNormal3f(-0.352000f, 0.624900f, -0.696800f);
	glTexCoord2f(0.198247f, 0.874117f);
	glVertex3f(1.574054f, 1.259806f, -0.087517f);
	glNormal3f(-0.309500f, -0.093100f, -0.946300f);
	glTexCoord2f(0.193763f, 0.574035f);
	glVertex3f(1.572553f, 1.163991f, -0.104923f);
	glNormal3f(0.033500f, 0.083800f, -0.995900f);
	glTexCoord2f(0.059961f, 0.573405f);
	glVertex3f(1.527769f, 1.163790f, -0.091093f);
	glNormal3f(-0.356100f, 0.488200f, -0.796800f);
	glTexCoord2f(0.063561f, 0.783442f);
	glVertex3f(1.528974f, 1.230854f, -0.092623f);
	glNormal3f(-0.136100f, 0.379500f, -0.915100f);
	glTexCoord2f(0.346122f, 0.849234f);
	glVertex3f(1.623548f, 1.251861f, -0.112656f);
	glNormal3f(0.000100f, 0.416500f, -0.909100f);
	glTexCoord2f(0.499999f, 0.858865f);
	glVertex3f(1.675051f, 1.254936f, -0.103868f);
	glNormal3f(-0.000000f, -0.007400f, -1.000000f);
	glTexCoord2f(0.499999f, 0.516251f);
	glVertex3f(1.675051f, 1.145541f, -0.120403f);
	glNormal3f(-0.136100f, 0.379500f, -0.915100f);
	glTexCoord2f(0.346122f, 0.849234f);
	glVertex3f(1.623548f, 1.251861f, -0.112656f);
	glNormal3f(-0.000000f, -0.007400f, -1.000000f);
	glTexCoord2f(0.499999f, 0.516251f);
	glVertex3f(1.675051f, 1.145541f, -0.120403f);
	glNormal3f(-0.187500f, -0.016300f, -0.982100f);
	glTexCoord2f(0.327413f, 0.532180f);
	glVertex3f(1.617286f, 1.150627f, -0.118719f);
	glNormal3f(-0.352000f, 0.624900f, -0.696800f);
	glTexCoord2f(0.198247f, 0.874117f);
	glVertex3f(1.574054f, 1.259806f, -0.087517f);
	glNormal3f(-0.136100f, 0.379500f, -0.915100f);
	glTexCoord2f(0.346122f, 0.849234f);
	glVertex3f(1.623548f, 1.251861f, -0.112656f);
	glNormal3f(-0.187500f, -0.016300f, -0.982100f);
	glTexCoord2f(0.327413f, 0.532180f);
	glVertex3f(1.617286f, 1.150627f, -0.118719f);
	glNormal3f(-0.352000f, 0.624900f, -0.696800f);
	glTexCoord2f(0.198247f, 0.874117f);
	glVertex3f(1.574054f, 1.259806f, -0.087517f);
	glNormal3f(-0.187500f, -0.016300f, -0.982100f);
	glTexCoord2f(0.327413f, 0.532180f);
	glVertex3f(1.617286f, 1.150627f, -0.118719f);
	glNormal3f(-0.309500f, -0.093100f, -0.946300f);
	glTexCoord2f(0.193763f, 0.574035f);
	glVertex3f(1.572553f, 1.163991f, -0.104923f);
	glNormal3f(-0.187500f, -0.016300f, -0.982100f);
	glTexCoord2f(0.327413f, 0.532180f);
	glVertex3f(1.617286f, 1.150627f, -0.118719f);
	glNormal3f(-0.000000f, -0.007400f, -1.000000f);
	glTexCoord2f(0.499999f, 0.516251f);
	glVertex3f(1.675051f, 1.145541f, -0.120403f);
	glNormal3f(-0.000000f, -0.026400f, -0.999700f);
	glTexCoord2f(0.499999f, 0.211212f);
	glVertex3f(1.675051f, 1.048143f, -0.106837f);
	glNormal3f(-0.187500f, -0.016300f, -0.982100f);
	glTexCoord2f(0.327413f, 0.532180f);
	glVertex3f(1.617286f, 1.150627f, -0.118719f);
	glNormal3f(-0.000000f, -0.026400f, -0.999700f);
	glTexCoord2f(0.499999f, 0.211212f);
	glVertex3f(1.675051f, 1.048143f, -0.106837f);
	glNormal3f(-0.213200f, -0.047300f, -0.975900f);
	glTexCoord2f(0.355644f, 0.204763f);
	glVertex3f(1.626735f, 1.046084f, -0.110344f);
	glNormal3f(-0.311100f, 0.639000f, 0.703500f);
	glTexCoord2f(0.177002f, 0.846500f);
	glVertex3f(1.566943f, 1.250988f, 0.024812f);
	glNormal3f(-0.478000f, 0.538500f, 0.693900f);
	glTexCoord2f(0.036976f, 0.769684f);
	glVertex3f(1.520076f, 1.226461f, 0.016767f);
	glNormal3f(-0.432100f, 0.045700f, 0.900700f);
	glTexCoord2f(0.095446f, 0.516912f);
	glVertex3f(1.539646f, 1.145752f, 0.044392f);
	glNormal3f(-0.684900f, -0.321700f, -0.653800f);
	glTexCoord2f(0.205899f, 0.081238f);
	glVertex3f(1.576615f, 1.006643f, -0.083536f);
	glNormal3f(-0.944600f, -0.314500f, 0.093600f);
	glTexCoord2f(0.074609f, 0.092012f);
	glVertex3f(1.532672f, 1.010083f, 0.014170f);
	glNormal3f(-0.995700f, -0.084900f, 0.037000f);
	glTexCoord2f(0.069453f, 0.203767f);
	glVertex3f(1.530946f, 1.045766f, 0.007630f);
	glNormal3f(-0.684900f, -0.321700f, -0.653800f);
	glTexCoord2f(0.205899f, 0.081238f);
	glVertex3f(1.576615f, 1.006643f, -0.083536f);
	glNormal3f(-0.995700f, -0.084900f, 0.037000f);
	glTexCoord2f(0.069453f, 0.203767f);
	glVertex3f(1.530946f, 1.045766f, 0.007630f);
	glNormal3f(-0.692000f, -0.100800f, -0.714800f);
	glTexCoord2f(0.210590f, 0.199862f);
	glVertex3f(1.578185f, 1.044519f, -0.083498f);
	glNormal3f(-0.000000f, -0.331200f, -0.943600f);
	glTexCoord2f(0.499999f, 0.079588f);
	glVertex3f(1.675051f, 1.006116f, -0.110426f);
	glNormal3f(-0.000000f, -0.668600f, -0.743600f);
	glTexCoord2f(0.499999f, 0.000000f);
	glVertex3f(1.675051f, 0.980704f, -0.088770f);
	glNormal3f(-0.217800f, -0.658200f, -0.720700f);
	glTexCoord2f(0.354431f, 0.002841f);
	glVertex3f(1.626329f, 0.981611f, -0.088510f);
	glNormal3f(-0.000000f, -0.331200f, -0.943600f);
	glTexCoord2f(0.499999f, 0.079588f);
	glVertex3f(1.675051f, 1.006116f, -0.110426f);
	glNormal3f(-0.217800f, -0.658200f, -0.720700f);
	glTexCoord2f(0.354431f, 0.002841f);
	glVertex3f(1.626329f, 0.981611f, -0.088510f);
	glNormal3f(-0.206200f, -0.321000f, -0.924400f);
	glTexCoord2f(0.360630f, 0.078927f);
	glVertex3f(1.628404f, 1.005905f, -0.111541f);
	glNormal3f(-0.581400f, 0.045100f, 0.812400f);
	glTexCoord2f(0.196111f, 0.216520f);
	glVertex3f(1.573339f, 1.049838f, 0.080483f);
	glNormal3f(-0.252800f, 0.085600f, 0.963700f);
	glTexCoord2f(0.348055f, 0.246408f);
	glVertex3f(1.624195f, 1.059381f, 0.090778f);
	glNormal3f(-0.313800f, 0.240900f, 0.918400f);
	glTexCoord2f(0.297724f, 0.530476f);
	glVertex3f(1.607349f, 1.150083f, 0.069463f);
	glNormal3f(-0.581400f, 0.045100f, 0.812400f);
	glTexCoord2f(0.196111f, 0.216520f);
	glVertex3f(1.573339f, 1.049838f, 0.080483f);
	glNormal3f(-0.313800f, 0.240900f, 0.918400f);
	glTexCoord2f(0.297724f, 0.530476f);
	glVertex3f(1.607349f, 1.150083f, 0.069463f);
	glNormal3f(-0.432100f, 0.045700f, 0.900700f);
	glTexCoord2f(0.095446f, 0.516912f);
	glVertex3f(1.539646f, 1.145752f, 0.044392f);
	glNormal3f(-0.513800f, -0.327000f, 0.793200f);
	glTexCoord2f(0.209511f, 0.088542f);
	glVertex3f(1.577824f, 1.008975f, 0.081243f);
	glNormal3f(-0.186300f, -0.185900f, 0.964700f);
	glTexCoord2f(0.297284f, 0.093487f);
	glVertex3f(1.607202f, 1.010554f, 0.087251f);
	glNormal3f(-0.198800f, -0.002100f, 0.980000f);
	glTexCoord2f(0.351649f, 0.171759f);
	glVertex3f(1.625398f, 1.035546f, 0.090998f);
	glNormal3f(-0.513800f, -0.327000f, 0.793200f);
	glTexCoord2f(0.209511f, 0.088542f);
	glVertex3f(1.577824f, 1.008975f, 0.081243f);
	glNormal3f(-0.198800f, -0.002100f, 0.980000f);
	glTexCoord2f(0.351649f, 0.171759f);
	glVertex3f(1.625398f, 1.035546f, 0.090998f);
	glNormal3f(-0.252800f, 0.085600f, 0.963700f);
	glTexCoord2f(0.348055f, 0.246408f);
	glVertex3f(1.624195f, 1.059381f, 0.090778f);
	glNormal3f(-0.513800f, -0.327000f, 0.793200f);
	glTexCoord2f(0.209511f, 0.088542f);
	glVertex3f(1.577824f, 1.008975f, 0.081243f);
	glNormal3f(-0.252800f, 0.085600f, 0.963700f);
	glTexCoord2f(0.348055f, 0.246408f);
	glVertex3f(1.624195f, 1.059381f, 0.090778f);
	glNormal3f(-0.581400f, 0.045100f, 0.812400f);
	glTexCoord2f(0.196111f, 0.216520f);
	glVertex3f(1.573339f, 1.049838f, 0.080483f);
	glNormal3f(-0.206200f, -0.321000f, -0.924400f);
	glTexCoord2f(0.360630f, 0.078927f);
	glVertex3f(1.628404f, 1.005905f, -0.111541f);
	glNormal3f(-0.217800f, -0.658200f, -0.720700f);
	glTexCoord2f(0.354431f, 0.002841f);
	glVertex3f(1.626329f, 0.981611f, -0.088510f);
	glNormal3f(-0.619300f, -0.616700f, -0.486000f);
	glTexCoord2f(0.228707f, 0.009512f);
	glVertex3f(1.584249f, 0.983741f, -0.066036f);
	glNormal3f(-0.206200f, -0.321000f, -0.924400f);
	glTexCoord2f(0.360630f, 0.078927f);
	glVertex3f(1.628404f, 1.005905f, -0.111541f);
	glNormal3f(-0.619300f, -0.616700f, -0.486000f);
	glTexCoord2f(0.228707f, 0.009512f);
	glVertex3f(1.584249f, 0.983741f, -0.066036f);
	glNormal3f(-0.684900f, -0.321700f, -0.653800f);
	glTexCoord2f(0.205899f, 0.081238f);
	glVertex3f(1.576615f, 1.006643f, -0.083536f);
	glNormal3f(-0.692000f, -0.100800f, -0.714800f);
	glTexCoord2f(0.210590f, 0.199862f);
	glVertex3f(1.578185f, 1.044519f, -0.083498f);
	glNormal3f(-0.213200f, -0.047300f, -0.975900f);
	glTexCoord2f(0.355644f, 0.204763f);
	glVertex3f(1.626735f, 1.046084f, -0.110344f);
	glNormal3f(-0.206200f, -0.321000f, -0.924400f);
	glTexCoord2f(0.360630f, 0.078927f);
	glVertex3f(1.628404f, 1.005905f, -0.111541f);
	glNormal3f(-0.692000f, -0.100800f, -0.714800f);
	glTexCoord2f(0.210590f, 0.199862f);
	glVertex3f(1.578185f, 1.044519f, -0.083498f);
	glNormal3f(-0.206200f, -0.321000f, -0.924400f);
	glTexCoord2f(0.360630f, 0.078927f);
	glVertex3f(1.628404f, 1.005905f, -0.111541f);
	glNormal3f(-0.684900f, -0.321700f, -0.653800f);
	glTexCoord2f(0.205899f, 0.081238f);
	glVertex3f(1.576615f, 1.006643f, -0.083536f);
	glNormal3f(-0.213200f, -0.047300f, -0.975900f);
	glTexCoord2f(0.355644f, 0.204763f);
	glVertex3f(1.626735f, 1.046084f, -0.110344f);
	glNormal3f(-0.000000f, -0.026400f, -0.999700f);
	glTexCoord2f(0.499999f, 0.211212f);
	glVertex3f(1.675051f, 1.048143f, -0.106837f);
	glNormal3f(-0.000000f, -0.331200f, -0.943600f);
	glTexCoord2f(0.499999f, 0.079588f);
	glVertex3f(1.675051f, 1.006116f, -0.110426f);
	glNormal3f(-0.213200f, -0.047300f, -0.975900f);
	glTexCoord2f(0.355644f, 0.204763f);
	glVertex3f(1.626735f, 1.046084f, -0.110344f);
	glNormal3f(-0.000000f, -0.331200f, -0.943600f);
	glTexCoord2f(0.499999f, 0.079588f);
	glVertex3f(1.675051f, 1.006116f, -0.110426f);
	glNormal3f(-0.206200f, -0.321000f, -0.924400f);
	glTexCoord2f(0.360630f, 0.078927f);
	glVertex3f(1.628404f, 1.005905f, -0.111541f);
	glNormal3f(-0.513800f, -0.327000f, 0.793200f);
	glTexCoord2f(0.209511f, 0.088542f);
	glVertex3f(1.577824f, 1.008975f, 0.081243f);
	glNormal3f(-0.521400f, -0.630900f, 0.574500f);
	glTexCoord2f(0.240099f, 0.011159f);
	glVertex3f(1.588062f, 0.984267f, 0.063352f);
	glNormal3f(-0.186300f, -0.185900f, 0.964700f);
	glTexCoord2f(0.297284f, 0.093487f);
	glVertex3f(1.607202f, 1.010554f, 0.087251f);
	glNormal3f(-0.684900f, -0.321700f, -0.653800f);
	glTexCoord2f(0.205899f, 0.081238f);
	glVertex3f(1.576615f, 1.006643f, -0.083536f);
	glNormal3f(-0.619300f, -0.616700f, -0.486000f);
	glTexCoord2f(0.228707f, 0.009512f);
	glVertex3f(1.584249f, 0.983741f, -0.066036f);
	glNormal3f(-0.772500f, -0.629100f, 0.086600f);
	glTexCoord2f(0.130578f, 0.024441f);
	glVertex3f(1.551405f, 0.988508f, 0.013574f);
	glNormal3f(-0.684900f, -0.321700f, -0.653800f);
	glTexCoord2f(0.205899f, 0.081238f);
	glVertex3f(1.576615f, 1.006643f, -0.083536f);
	glNormal3f(-0.772500f, -0.629100f, 0.086600f);
	glTexCoord2f(0.130578f, 0.024441f);
	glVertex3f(1.551405f, 0.988508f, 0.013574f);
	glNormal3f(-0.944600f, -0.314500f, 0.093600f);
	glTexCoord2f(0.074609f, 0.092012f);
	glVertex3f(1.532672f, 1.010083f, 0.014170f);
	glNormal3f(-0.944600f, -0.314500f, 0.093600f);
	glTexCoord2f(0.074609f, 0.092012f);
	glVertex3f(1.532672f, 1.010083f, 0.014170f);
	glNormal3f(-0.772500f, -0.629100f, 0.086600f);
	glTexCoord2f(0.130578f, 0.024441f);
	glVertex3f(1.551405f, 0.988508f, 0.013574f);
	glNormal3f(-0.521400f, -0.630900f, 0.574500f);
	glTexCoord2f(0.240099f, 0.011159f);
	glVertex3f(1.588062f, 0.984267f, 0.063352f);
	glNormal3f(-0.944600f, -0.314500f, 0.093600f);
	glTexCoord2f(0.074609f, 0.092012f);
	glVertex3f(1.532672f, 1.010083f, 0.014170f);
	glNormal3f(-0.521400f, -0.630900f, 0.574500f);
	glTexCoord2f(0.240099f, 0.011159f);
	glVertex3f(1.588062f, 0.984267f, 0.063352f);
	glNormal3f(-0.513800f, -0.327000f, 0.793200f);
	glTexCoord2f(0.209511f, 0.088542f);
	glVertex3f(1.577824f, 1.008975f, 0.081243f);
	glNormal3f(-0.167000f, -0.418100f, 0.892900f);
	glTexCoord2f(0.355258f, 0.096757f);
	glVertex3f(1.626606f, 1.011598f, 0.091219f);
	glNormal3f(-0.163700f, -0.559600f, 0.812400f);
	glTexCoord2f(0.351276f, 0.006270f);
	glVertex3f(1.625273f, 0.982706f, 0.071010f);
	glNormal3f(-0.000000f, -0.567400f, 0.823400f);
	glTexCoord2f(0.499999f, 0.003414f);
	glVertex3f(1.675051f, 0.981794f, 0.078602f);
	glNormal3f(-0.167000f, -0.418100f, 0.892900f);
	glTexCoord2f(0.355258f, 0.096757f);
	glVertex3f(1.626606f, 1.011598f, 0.091219f);
	glNormal3f(-0.000000f, -0.567400f, 0.823400f);
	glTexCoord2f(0.499999f, 0.003414f);
	glVertex3f(1.675051f, 0.981794f, 0.078602f);
	glNormal3f(-0.000500f, -0.289500f, 0.957200f);
	glTexCoord2f(0.499999f, 0.106237f);
	glVertex3f(1.675051f, 1.014625f, 0.101141f);
	glNormal3f(-0.198800f, -0.002100f, 0.980000f);
	glTexCoord2f(0.351649f, 0.171759f);
	glVertex3f(1.625398f, 1.035546f, 0.090998f);
	glNormal3f(-0.278000f, 0.102800f, 0.955100f);
	glTexCoord2f(0.399387f, 0.256505f);
	glVertex3f(1.641376f, 1.062605f, 0.094256f);
	glNormal3f(-0.252800f, 0.085600f, 0.963700f);
	glTexCoord2f(0.348055f, 0.246408f);
	glVertex3f(1.624195f, 1.059381f, 0.090778f);
	glNormal3f(0.219700f, 0.470400f, 0.854700f);
	glTexCoord2f(0.710469f, 0.822275f);
	glVertex3f(1.745496f, 1.243253f, 0.036376f);
	glNormal3f(0.307000f, 0.290400f, 0.906300f);
	glTexCoord2f(0.674413f, 0.722646f);
	glVertex3f(1.733428f, 1.211442f, 0.050295f);
	glNormal3f(0.309100f, 0.244700f, 0.919000f);
	glTexCoord2f(0.702276f, 0.530476f);
	glVertex3f(1.742754f, 1.150083f, 0.069463f);
	glNormal3f(0.219700f, 0.470400f, 0.854700f);
	glTexCoord2f(0.710469f, 0.822275f);
	glVertex3f(1.745496f, 1.243253f, 0.036376f);
	glNormal3f(0.309100f, 0.244700f, 0.919000f);
	glTexCoord2f(0.702276f, 0.530476f);
	glVertex3f(1.742754f, 1.150083f, 0.069463f);
	glNormal3f(0.434000f, 0.046500f, 0.899700f);
	glTexCoord2f(0.904551f, 0.516912f);
	glVertex3f(1.810456f, 1.145752f, 0.044392f);
	glNormal3f(0.219700f, 0.470400f, 0.854700f);
	glTexCoord2f(0.710469f, 0.822275f);
	glVertex3f(1.745496f, 1.243253f, 0.036376f);
	glNormal3f(0.434000f, 0.046500f, 0.899700f);
	glTexCoord2f(0.904551f, 0.516912f);
	glVertex3f(1.810456f, 1.145752f, 0.044392f);
	glNormal3f(0.310800f, 0.639100f, 0.703500f);
	glTexCoord2f(0.822998f, 0.846500f);
	glVertex3f(1.783160f, 1.250988f, 0.024812f);
	glNormal3f(0.189500f, 0.152800f, 0.969900f);
	glTexCoord2f(0.499999f, 0.346299f);
	glVertex3f(1.675051f, 1.091276f, 0.099363f);
	glNormal3f(-0.204500f, 0.018000f, 0.978700f);
	glTexCoord2f(0.454167f, 0.267279f);
	glVertex3f(1.659711f, 1.066045f, 0.099340f);
	glNormal3f(0.014800f, 0.070300f, 0.997400f);
	glTexCoord2f(0.499999f, 0.276295f);
	glVertex3f(1.675051f, 1.068924f, 0.102446f);
	glNormal3f(0.307000f, 0.290400f, 0.906300f);
	glTexCoord2f(0.674413f, 0.722646f);
	glVertex3f(1.733428f, 1.211442f, 0.050295f);
	glNormal3f(0.301000f, 0.216600f, 0.928700f);
	glTexCoord2f(0.607177f, 0.536853f);
	glVertex3f(1.710924f, 1.152119f, 0.081249f);
	glNormal3f(0.309100f, 0.244700f, 0.919000f);
	glTexCoord2f(0.702276f, 0.530476f);
	glVertex3f(1.742754f, 1.150083f, 0.069463f);
	glNormal3f(-0.167000f, -0.418100f, 0.892900f);
	glTexCoord2f(0.355258f, 0.096757f);
	glVertex3f(1.626606f, 1.011598f, 0.091219f);
	glNormal3f(-0.189800f, -0.556800f, 0.808600f);
	glTexCoord2f(0.287043f, 0.009095f);
	glVertex3f(1.603774f, 0.983608f, 0.066585f);
	glNormal3f(-0.163700f, -0.559600f, 0.812400f);
	glTexCoord2f(0.351276f, 0.006270f);
	glVertex3f(1.625273f, 0.982706f, 0.071010f);
	glNormal3f(-0.221200f, 0.468600f, 0.855300f);
	glTexCoord2f(0.280449f, 0.824229f);
	glVertex3f(1.601567f, 1.243877f, 0.035443f);
	glNormal3f(-0.407800f, 0.825000f, 0.391300f);
	glTexCoord2f(0.261922f, 0.946169f);
	glVertex3f(1.595366f, 1.282812f, -0.012666f);
	glNormal3f(-0.311100f, 0.639000f, 0.703500f);
	glTexCoord2f(0.177002f, 0.846500f);
	glVertex3f(1.566943f, 1.250988f, 0.024812f);
	glNormal3f(-0.308200f, 0.290300f, 0.906000f);
	glTexCoord2f(0.324072f, 0.712229f);
	glVertex3f(1.616168f, 1.208116f, 0.051334f);
	glNormal3f(-0.221200f, 0.468600f, 0.855300f);
	glTexCoord2f(0.280449f, 0.824229f);
	glVertex3f(1.601567f, 1.243877f, 0.035443f);
	glNormal3f(-0.311100f, 0.639000f, 0.703500f);
	glTexCoord2f(0.177002f, 0.846500f);
	glVertex3f(1.566943f, 1.250988f, 0.024812f);
	glNormal3f(-0.308200f, 0.290300f, 0.906000f);
	glTexCoord2f(0.324072f, 0.712229f);
	glVertex3f(1.616168f, 1.208116f, 0.051334f);
	glNormal3f(-0.311100f, 0.639000f, 0.703500f);
	glTexCoord2f(0.177002f, 0.846500f);
	glVertex3f(1.566943f, 1.250988f, 0.024812f);
	glNormal3f(-0.432100f, 0.045700f, 0.900700f);
	glTexCoord2f(0.095446f, 0.516912f);
	glVertex3f(1.539646f, 1.145752f, 0.044392f);
	glNormal3f(-0.308200f, 0.290300f, 0.906000f);
	glTexCoord2f(0.324072f, 0.712229f);
	glVertex3f(1.616168f, 1.208116f, 0.051334f);
	glNormal3f(-0.432100f, 0.045700f, 0.900700f);
	glTexCoord2f(0.095446f, 0.516912f);
	glVertex3f(1.539646f, 1.145752f, 0.044392f);
	glNormal3f(-0.313800f, 0.240900f, 0.918400f);
	glTexCoord2f(0.297724f, 0.530476f);
	glVertex3f(1.607349f, 1.150083f, 0.069463f);
	glNormal3f(-0.322000f, 0.207600f, 0.923700f);
	glTexCoord2f(0.392396f, 0.536825f);
	glVertex3f(1.639036f, 1.152110f, 0.081196f);
	glNormal3f(-0.308200f, 0.290300f, 0.906000f);
	glTexCoord2f(0.324072f, 0.712229f);
	glVertex3f(1.616168f, 1.208116f, 0.051334f);
	glNormal3f(-0.313800f, 0.240900f, 0.918400f);
	glTexCoord2f(0.297724f, 0.530476f);
	glVertex3f(1.607349f, 1.150083f, 0.069463f);
	glNormal3f(-0.519300f, 0.854600f, -0.000000f);
	glTexCoord2f(0.258331f, 0.969799f);
	glVertex3f(1.594164f, 1.290357f, -0.033756f);
	glNormal3f(-0.373500f, 0.789800f, -0.486500f);
	glTexCoord2f(0.288058f, 0.956952f);
	glVertex3f(1.604114f, 1.286255f, -0.069274f);
	glNormal3f(-0.352000f, 0.624900f, -0.696800f);
	glTexCoord2f(0.198247f, 0.874117f);
	glVertex3f(1.574054f, 1.259806f, -0.087517f);
	glNormal3f(-0.519300f, 0.854600f, -0.000000f);
	glTexCoord2f(0.258331f, 0.969799f);
	glVertex3f(1.594164f, 1.290357f, -0.033756f);
	glNormal3f(-0.352000f, 0.624900f, -0.696800f);
	glTexCoord2f(0.198247f, 0.874117f);
	glVertex3f(1.574054f, 1.259806f, -0.087517f);
	glNormal3f(-0.468100f, 0.883600f, 0.012200f);
	glTexCoord2f(0.138911f, 0.896867f);
	glVertex3f(1.554194f, 1.267070f, -0.035805f);
	glNormal3f(-0.147200f, 0.693400f, -0.705300f);
	glTexCoord2f(0.334060f, 0.947102f);
	glVertex3f(1.619511f, 1.283110f, -0.077817f);
	glNormal3f(0.000200f, 0.652500f, -0.757800f);
	glTexCoord2f(0.499999f, 0.947428f);
	glVertex3f(1.675051f, 1.283214f, -0.087347f);
	glNormal3f(0.000100f, 0.416500f, -0.909100f);
	glTexCoord2f(0.499999f, 0.858865f);
	glVertex3f(1.675051f, 1.254936f, -0.103868f);
	glNormal3f(-0.147200f, 0.693400f, -0.705300f);
	glTexCoord2f(0.334060f, 0.947102f);
	glVertex3f(1.619511f, 1.283110f, -0.077817f);
	glNormal3f(0.000100f, 0.416500f, -0.909100f);
	glTexCoord2f(0.499999f, 0.858865f);
	glVertex3f(1.675051f, 1.254936f, -0.103868f);
	glNormal3f(-0.136100f, 0.379500f, -0.915100f);
	glTexCoord2f(0.346122f, 0.849234f);
	glVertex3f(1.623548f, 1.251861f, -0.112656f);
	glNormal3f(-0.373500f, 0.789800f, -0.486500f);
	glTexCoord2f(0.288058f, 0.956952f);
	glVertex3f(1.604114f, 1.286255f, -0.069274f);
	glNormal3f(-0.147200f, 0.693400f, -0.705300f);
	glTexCoord2f(0.334060f, 0.947102f);
	glVertex3f(1.619511f, 1.283110f, -0.077817f);
	glNormal3f(-0.136100f, 0.379500f, -0.915100f);
	glTexCoord2f(0.346122f, 0.849234f);
	glVertex3f(1.623548f, 1.251861f, -0.112656f);
	glNormal3f(-0.373500f, 0.789800f, -0.486500f);
	glTexCoord2f(0.288058f, 0.956952f);
	glVertex3f(1.604114f, 1.286255f, -0.069274f);
	glNormal3f(-0.136100f, 0.379500f, -0.915100f);
	glTexCoord2f(0.346122f, 0.849234f);
	glVertex3f(1.623548f, 1.251861f, -0.112656f);
	glNormal3f(-0.352000f, 0.624900f, -0.696800f);
	glTexCoord2f(0.198247f, 0.874117f);
	glVertex3f(1.574054f, 1.259806f, -0.087517f);
	glNormal3f(-0.000000f, 1.000000f, 0.000900f);
	glTexCoord2f(0.499999f, 0.000000f);
	glVertex3f(1.675051f, 0.980704f, -0.088770f);
	glNormal3f(-0.034300f, 0.999400f, -0.004200f);
	glTexCoord2f(0.645569f, 0.002841f);
	glVertex3f(1.723774f, 0.981611f, -0.088510f);
	glNormal3f(-0.028400f, 0.999600f, -0.002300f);
	glTexCoord2f(0.644049f, 0.002841f);
	glVertex3f(1.723265f, 0.981611f, -0.093797f);
	glNormal3f(-0.000000f, 1.000000f, 0.000900f);
	glTexCoord2f(0.499999f, 0.000000f);
	glVertex3f(1.675051f, 0.980704f, -0.088770f);
	glNormal3f(-0.028400f, 0.999600f, -0.002300f);
	glTexCoord2f(0.644049f, 0.002841f);
	glVertex3f(1.723265f, 0.981611f, -0.093797f);
	glNormal3f(-0.000000f, 1.000000f, 0.000900f);
	glTexCoord2f(0.499999f, 0.000000f);
	glVertex3f(1.675051f, 0.980704f, -0.094073f);
	glNormal3f(-0.034300f, 0.999400f, -0.004200f);
	glTexCoord2f(0.645569f, 0.002841f);
	glVertex3f(1.723774f, 0.981611f, -0.088510f);
	glNormal3f(-0.031800f, 0.999000f, -0.031900f);
	glTexCoord2f(0.771290f, 0.009512f);
	glVertex3f(1.765853f, 0.983741f, -0.066036f);
	glNormal3f(-0.036900f, 0.999100f, -0.022500f);
	glTexCoord2f(0.777531f, 0.009512f);
	glVertex3f(1.767942f, 0.983741f, -0.069936f);
	glNormal3f(-0.034300f, 0.999400f, -0.004200f);
	glTexCoord2f(0.645569f, 0.002841f);
	glVertex3f(1.723774f, 0.981611f, -0.088510f);
	glNormal3f(-0.036900f, 0.999100f, -0.022500f);
	glTexCoord2f(0.777531f, 0.009512f);
	glVertex3f(1.767942f, 0.983741f, -0.069936f);
	glNormal3f(-0.028400f, 0.999600f, -0.002300f);
	glTexCoord2f(0.644049f, 0.002841f);
	glVertex3f(1.723265f, 0.981611f, -0.093797f);
	glNormal3f(-0.041500f, 0.998700f, 0.030200f);
	glTexCoord2f(0.759898f, 0.011159f);
	glVertex3f(1.762040f, 0.984267f, 0.063352f);
	glNormal3f(-0.030700f, 0.999500f, 0.003400f);
	glTexCoord2f(0.648724f, 0.006270f);
	glVertex3f(1.724830f, 0.982706f, 0.071010f);
	glNormal3f(-0.027100f, 0.999600f, 0.002100f);
	glTexCoord2f(0.647398f, 0.006270f);
	glVertex3f(1.724386f, 0.982706f, 0.075568f);
	glNormal3f(-0.041500f, 0.998700f, 0.030200f);
	glTexCoord2f(0.759898f, 0.011159f);
	glVertex3f(1.762040f, 0.984267f, 0.063352f);
	glNormal3f(-0.027100f, 0.999600f, 0.002100f);
	glTexCoord2f(0.647398f, 0.006270f);
	glVertex3f(1.724386f, 0.982706f, 0.075568f);
	glNormal3f(-0.041100f, 0.998800f, 0.025900f);
	glTexCoord2f(0.765434f, 0.011159f);
	glVertex3f(1.763893f, 0.984267f, 0.067436f);
	glNormal3f(-0.031800f, 0.999000f, -0.031900f);
	glTexCoord2f(0.771290f, 0.009512f);
	glVertex3f(1.765853f, 0.983741f, -0.066036f);
	glNormal3f(-0.032400f, 0.999500f, -0.001900f);
	glTexCoord2f(0.869419f, 0.024441f);
	glVertex3f(1.798697f, 0.988508f, 0.013574f);
	glNormal3f(-0.034200f, 0.999400f, 0.006600f);
	glTexCoord2f(0.881716f, 0.024441f);
	glVertex3f(1.802813f, 0.988508f, 0.014586f);
	glNormal3f(-0.031800f, 0.999000f, -0.031900f);
	glTexCoord2f(0.771290f, 0.009512f);
	glVertex3f(1.765853f, 0.983741f, -0.066036f);
	glNormal3f(-0.034200f, 0.999400f, 0.006600f);
	glTexCoord2f(0.881716f, 0.024441f);
	glVertex3f(1.802813f, 0.988508f, 0.014586f);
	glNormal3f(-0.036900f, 0.999100f, -0.022500f);
	glTexCoord2f(0.777531f, 0.009512f);
	glVertex3f(1.767942f, 0.983741f, -0.069936f);
	glNormal3f(-0.032400f, 0.999500f, -0.001900f);
	glTexCoord2f(0.869419f, 0.024441f);
	glVertex3f(1.798697f, 0.988508f, 0.013574f);
	glNormal3f(-0.041500f, 0.998700f, 0.030200f);
	glTexCoord2f(0.759898f, 0.011159f);
	glVertex3f(1.762040f, 0.984267f, 0.063352f);
	glNormal3f(-0.041100f, 0.998800f, 0.025900f);
	glTexCoord2f(0.765434f, 0.011159f);
	glVertex3f(1.763893f, 0.984267f, 0.067436f);
	glNormal3f(-0.032400f, 0.999500f, -0.001900f);
	glTexCoord2f(0.869419f, 0.024441f);
	glVertex3f(1.798697f, 0.988508f, 0.013574f);
	glNormal3f(-0.041100f, 0.998800f, 0.025900f);
	glTexCoord2f(0.765434f, 0.011159f);
	glVertex3f(1.763893f, 0.984267f, 0.067436f);
	glNormal3f(-0.034200f, 0.999400f, 0.006600f);
	glTexCoord2f(0.881716f, 0.024441f);
	glVertex3f(1.802813f, 0.988508f, 0.014586f);
	glNormal3f(-0.030700f, 0.999500f, 0.003400f);
	glTexCoord2f(0.648724f, 0.006270f);
	glVertex3f(1.724830f, 0.982706f, 0.071010f);
	glNormal3f(-0.000000f, 1.000000f, -0.000900f);
	glTexCoord2f(0.499999f, 0.003414f);
	glVertex3f(1.675051f, 0.981794f, 0.078602f);
	glNormal3f(-0.000000f, 1.000000f, -0.000900f);
	glTexCoord2f(0.499999f, 0.003414f);
	glVertex3f(1.675051f, 0.981794f, 0.083627f);
	glNormal3f(-0.030700f, 0.999500f, 0.003400f);
	glTexCoord2f(0.648724f, 0.006270f);
	glVertex3f(1.724830f, 0.982706f, 0.071010f);
	glNormal3f(-0.000000f, 1.000000f, -0.000900f);
	glTexCoord2f(0.499999f, 0.003414f);
	glVertex3f(1.675051f, 0.981794f, 0.083627f);
	glNormal3f(-0.027100f, 0.999600f, 0.002100f);
	glTexCoord2f(0.647398f, 0.006270f);
	glVertex3f(1.724386f, 0.982706f, 0.075568f);
	glNormal3f(-0.000000f, 1.000000f, 0.000900f);
	glTexCoord2f(0.499999f, 0.000000f);
	glVertex3f(1.675051f, 0.980704f, -0.088770f);
	glNormal3f(-0.000000f, 1.000000f, 0.000900f);
	glTexCoord2f(0.499999f, 0.000000f);
	glVertex3f(1.675051f, 0.980704f, -0.094073f);
	glNormal3f(0.028400f, 0.999600f, -0.002300f);
	glTexCoord2f(0.355948f, 0.002841f);
	glVertex3f(1.626837f, 0.981611f, -0.093797f);
	glNormal3f(-0.000000f, 1.000000f, 0.000900f);
	glTexCoord2f(0.499999f, 0.000000f);
	glVertex3f(1.675051f, 0.980704f, -0.088770f);
	glNormal3f(0.028400f, 0.999600f, -0.002300f);
	glTexCoord2f(0.355948f, 0.002841f);
	glVertex3f(1.626837f, 0.981611f, -0.093797f);
	glNormal3f(0.034300f, 0.999400f, -0.004200f);
	glTexCoord2f(0.354431f, 0.002841f);
	glVertex3f(1.626329f, 0.981611f, -0.088510f);
	glNormal3f(0.034300f, 0.999400f, -0.004200f);
	glTexCoord2f(0.354431f, 0.002841f);
	glVertex3f(1.626329f, 0.981611f, -0.088510f);
	glNormal3f(0.028400f, 0.999600f, -0.002300f);
	glTexCoord2f(0.355948f, 0.002841f);
	glVertex3f(1.626837f, 0.981611f, -0.093797f);
	glNormal3f(0.036900f, 0.999100f, -0.022500f);
	glTexCoord2f(0.222469f, 0.009512f);
	glVertex3f(1.582161f, 0.983741f, -0.069936f);
	glNormal3f(0.034300f, 0.999400f, -0.004200f);
	glTexCoord2f(0.354431f, 0.002841f);
	glVertex3f(1.626329f, 0.981611f, -0.088510f);
	glNormal3f(0.036900f, 0.999100f, -0.022500f);
	glTexCoord2f(0.222469f, 0.009512f);
	glVertex3f(1.582161f, 0.983741f, -0.069936f);
	glNormal3f(0.031800f, 0.999000f, -0.031900f);
	glTexCoord2f(0.228707f, 0.009512f);
	glVertex3f(1.584249f, 0.983741f, -0.066036f);
	glNormal3f(0.031800f, 0.999000f, -0.031900f);
	glTexCoord2f(0.228707f, 0.009512f);
	glVertex3f(1.584249f, 0.983741f, -0.066036f);
	glNormal3f(0.036900f, 0.999100f, -0.022500f);
	glTexCoord2f(0.222469f, 0.009512f);
	glVertex3f(1.582161f, 0.983741f, -0.069936f);
	glNormal3f(0.034100f, 0.999400f, 0.006600f);
	glTexCoord2f(0.118284f, 0.024441f);
	glVertex3f(1.547290f, 0.988508f, 0.014586f);
	glNormal3f(0.031800f, 0.999000f, -0.031900f);
	glTexCoord2f(0.228707f, 0.009512f);
	glVertex3f(1.584249f, 0.983741f, -0.066036f);
	glNormal3f(0.034100f, 0.999400f, 0.006600f);
	glTexCoord2f(0.118284f, 0.024441f);
	glVertex3f(1.547290f, 0.988508f, 0.014586f);
	glNormal3f(0.032400f, 0.999500f, -0.001900f);
	glTexCoord2f(0.130578f, 0.024441f);
	glVertex3f(1.551405f, 0.988508f, 0.013574f);
	glNormal3f(0.032400f, 0.999500f, -0.001900f);
	glTexCoord2f(0.130578f, 0.024441f);
	glVertex3f(1.551405f, 0.988508f, 0.013574f);
	glNormal3f(0.034100f, 0.999400f, 0.006600f);
	glTexCoord2f(0.118284f, 0.024441f);
	glVertex3f(1.547290f, 0.988508f, 0.014586f);
	glNormal3f(0.041100f, 0.998800f, 0.025900f);
	glTexCoord2f(0.234563f, 0.011159f);
	glVertex3f(1.586209f, 0.984267f, 0.067436f);
	glNormal3f(0.032400f, 0.999500f, -0.001900f);
	glTexCoord2f(0.130578f, 0.024441f);
	glVertex3f(1.551405f, 0.988508f, 0.013574f);
	glNormal3f(0.041100f, 0.998800f, 0.025900f);
	glTexCoord2f(0.234563f, 0.011159f);
	glVertex3f(1.586209f, 0.984267f, 0.067436f);
	glNormal3f(0.041500f, 0.998700f, 0.030200f);
	glTexCoord2f(0.240099f, 0.011159f);
	glVertex3f(1.588062f, 0.984267f, 0.063352f);
	glNormal3f(0.030700f, 0.999500f, 0.003400f);
	glTexCoord2f(0.351276f, 0.006270f);
	glVertex3f(1.625273f, 0.982706f, 0.071010f);
	glNormal3f(0.027100f, 0.999600f, 0.002100f);
	glTexCoord2f(0.352599f, 0.006270f);
	glVertex3f(1.625716f, 0.982706f, 0.075568f);
	glNormal3f(-0.000000f, 1.000000f, -0.000900f);
	glTexCoord2f(0.499999f, 0.003414f);
	glVertex3f(1.675051f, 0.981794f, 0.083627f);
	glNormal3f(0.030700f, 0.999500f, 0.003400f);
	glTexCoord2f(0.351276f, 0.006270f);
	glVertex3f(1.625273f, 0.982706f, 0.071010f);
	glNormal3f(-0.000000f, 1.000000f, -0.000900f);
	glTexCoord2f(0.499999f, 0.003414f);
	glVertex3f(1.675051f, 0.981794f, 0.083627f);
	glNormal3f(-0.000000f, 1.000000f, -0.000900f);
	glTexCoord2f(0.499999f, 0.003414f);
	glVertex3f(1.675051f, 0.981794f, 0.078602f);
	glNormal3f(0.027100f, 0.999600f, 0.002100f);
	glTexCoord2f(0.352599f, 0.006270f);
	glVertex3f(1.625716f, 0.982706f, 0.075568f);
	glNormal3f(0.030700f, 0.999500f, 0.003400f);
	glTexCoord2f(0.351276f, 0.006270f);
	glVertex3f(1.625273f, 0.982706f, 0.071010f);
	glNormal3f(0.039400f, 0.999200f, 0.006400f);
	glTexCoord2f(0.287043f, 0.009095f);
	glVertex3f(1.603774f, 0.983608f, 0.066585f);
	glNormal3f(0.027100f, 0.999600f, 0.002100f);
	glTexCoord2f(0.352599f, 0.006270f);
	glVertex3f(1.625716f, 0.982706f, 0.075568f);
	glNormal3f(0.039400f, 0.999200f, 0.006400f);
	glTexCoord2f(0.287043f, 0.009095f);
	glVertex3f(1.603774f, 0.983608f, 0.066585f);
	glNormal3f(0.041500f, 0.998700f, 0.030200f);
	glTexCoord2f(0.240099f, 0.011159f);
	glVertex3f(1.588062f, 0.984267f, 0.063352f);
	glNormal3f(0.027100f, 0.999600f, 0.002100f);
	glTexCoord2f(0.352599f, 0.006270f);
	glVertex3f(1.625716f, 0.982706f, 0.075568f);
	glNormal3f(0.041500f, 0.998700f, 0.030200f);
	glTexCoord2f(0.240099f, 0.011159f);
	glVertex3f(1.588062f, 0.984267f, 0.063352f);
	glNormal3f(0.041100f, 0.998800f, 0.025900f);
	glTexCoord2f(0.234563f, 0.011159f);
	glVertex3f(1.586209f, 0.984267f, 0.067436f);
	glEnd();
}

void cloth() {
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[currentTexIndex]);
	glPushMatrix();
	glColor3f(1, 1, 1);
	glTranslatef(-2, -1.75, .075);
	glScalef(1.2, 1.5, 1.7);
	drawCloth();
	glPopMatrix();
	glDisable(GL_TEXTURE_2D);
}

void walk(float deltaTime) {
	if (!isWalking) return;

	walkTime += deltaTime * walkSpeed;

	float swing = sinf(walkTime);
	float swingLeg = swing * 30.0f;
	float swingArm;

	// Legs
	RLegAngleX = swingLeg;
	LLegAngleX = -swingLeg;
	RKneeAngleX = fmaxf(-swing * 20.0f, 0.0f);
	LKneeAngleX = fmaxf(swing * 20.0f, 0.0f);

	if (swing > 0)
		swingArm = swing * 35.0f;
	else
		swingArm = swing * 15.0f;

	// Arms
	RArmAngleY = -swingArm;
	LArmAngleY = -swingArm;

	// Forearm
	RForearmAngleY = -swingArm * 0.3f;
	LForearmAngleY = -swingArm * 0.3f;

	RArmAngleZ = -70;
	LArmAngleZ = 70;
}


void flipAnim(float deltaTime) {
	if (!isFlipping) return;

	flipTime += deltaTime;
	float t = flipTime / flipDuration;

	// clamp 0..1
	if (t > 1.0f) t = 1.0f;

	// simple ease-in-out for rotation
	auto easeInOut = [](float x) {
		return x < 0.5f ? 2.f * x * x : 1.f - powf(-2.f * x + 2.f, 2.f) / 2.f;
		};

	// Phase A (0–0.2): crouch
	if (t < 0.20f) {
		float u = t / 0.20f;
		RKneeAngleX = LKneeAngleX = 80.0f * u;
		RArmAngleZ = -50.0f * u;
		LArmAngleZ = 50.0f * u;
		jumpOffsetY = 0.0f;
		flipRotX = 0.0f;
	}
	// Phase B (0.20–0.80): jump + rotate + tuck
	else if (t < 0.80f) {
		float u = (t - 0.20f) / 0.60f;          // 0..1
		jumpOffsetY = flipHeight * sinf(u * 3.14159f);
		// full 360° across this window
		flipRotX = 360.0f * easeInOut(u);

		// tuck a bit mid-air
		float tuck = sinf(u * 3.14159f);
		RKneeAngleX = LKneeAngleX = 40.0f + 30.0f * tuck;
		RArmAngleZ = -20.0f * (1.0f - tuck);
		LArmAngleZ = 20.0f * (1.0f - tuck);
	}
	// Phase C (0.80–1.00): land & recover
	else {
		float u = (t - 0.80f) / 0.20f;
		jumpOffsetY = (1.0f - u) * 0.15f;       // small compress on landing
		flipRotX = 360.0f;                      // finished the loop
		RKneeAngleX = LKneeAngleX = 20.0f * (1.0f - u);
		RArmAngleZ = 0.0f;
		LArmAngleZ = 0.0f;
	}

	// end & cleanup
	if (flipTime >= flipDuration) {
		isFlipping = false;
		flipTime = 0.0f;
		flipRotX = 0.0f;
		jumpOffsetY = 0.0f;
		// optional: resetToTPose();  // comment out if you prefer keeping the stance
	}
}

void run(float deltaTime) {
	if (!isRunning) return;

	runTime += deltaTime * runSpeed;

	// Faster oscillation
	float swing = sinf(runTime * 2.0f);

	// Legs
	float swingLeg = swing * 65.0f;
	RLegAngleX = swingLeg;
	LLegAngleX = -swingLeg;

	// Knees bend
	RKneeAngleX = fmaxf(-swing * 60.0f, 0.0f);
	LKneeAngleX = fmaxf(swing * 60.0f, 0.0f);

	// Arms
	float swingArm;
	if (swing < 0)
		swingArm = swing * 50.0f;
	else
		swingArm = swing * 25.0f;

	// Shoulders swing
	RArmAngleY = -swingArm;
	LArmAngleY = -swingArm;

	RArmAngleZ = -70;
	LArmAngleZ = 70;

	// Forearms
	float fixedForearmBend = 70.0f;
	RForearmAngleY = -swingArm - fixedForearmBend;
	LForearmAngleY = -swingArm + fixedForearmBend;
}

void jump(float deltaTime) {
	if (!isJumping) return;

	jumpTime += deltaTime;
	float phase = jumpTime / jumpDuration;

	if (phase < 0.25f) {
		// -----------------------
		// Phase 1: Drop arms down (T ? side)
		// -----------------------
		float t = phase / 0.25f;
		RArmAngleZ = -70.0f * t;
		LArmAngleZ = 70.0f * t;
		RKneeAngleX = LKneeAngleX = 0.0f;
		jumpOffsetY = 0.0f;
	}
	else if (phase < 0.45f) {
		// -----------------------
		// Phase 2: Bend knees (arms stay at side)
		// -----------------------
		float t = (phase - 0.25f) / 0.20f;
		RKneeAngleX = LKneeAngleX = 60.0f * t;
		RArmAngleZ = -70.0f;
		LArmAngleZ = 70.0f;
		jumpOffsetY = 0.0f;
	}
	else if (phase < 0.75f) {
		// -----------------------
		// Phase 3: Jump up (arms raise to T, knees straighten)
		// -----------------------
		float t = (phase - 0.45f) / 0.30f;
		jumpOffsetY = jumpHeight * sinf(t * 3.14159f);
		RKneeAngleX = LKneeAngleX = 60.0f * (1.0f - t);
		RArmAngleZ = -70.0f + 70.0f * t;
		LArmAngleZ = 70.0f - 70.0f * t;
	}
	else if (phase < 0.95f) {
		// -----------------------
		// Phase 4: Fall down (arms lower again)
		// -----------------------
		float t = (phase - 0.75f) / 0.20f;
		jumpOffsetY = 0.0f;
		RKneeAngleX = LKneeAngleX = 30.0f * (1.0f - t);
		RArmAngleZ = 0.0f - 70.0f * t;
		LArmAngleZ = 0.0f + 70.0f * t;
	}
	else {
		// -----------------------
		// Phase 5: Recovery (stand straight, arms at side)
		// -----------------------
		float t = phase / 0.5f;
		if (t > 1.0f) t = 1.0f;
		RKneeAngleX = LKneeAngleX = 0.0f;
		RArmAngleZ = -70.0f + 70.0f * t;
		LArmAngleZ = 70.0f - 70.0f * t;
		jumpOffsetY = 0.0f;

		// End animation
		isJumping = false;
		jumpTime = 0.0f;
	}
}

void drawCloud() {
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[1]);

	glPushMatrix();
	glTranslatef(cloudX, cloudY, 0);
	glColor3f(0.9f, 0.9f, 1.0f);

	GLUquadric* quad = gluNewQuadric();
	gluQuadricDrawStyle(quad, GLU_FILL);
	gluQuadricNormals(quad, GLU_SMOOTH);
	gluQuadricTexture(quad, GL_TRUE);

	// Center sphere (main body)
	gluSphere(quad, 0.2, 16, 16);

	// Left sphere
	glPushMatrix();
	glTranslatef(-0.25f, 0.0f, 0.0f);
	gluSphere(quad, 0.16, 16, 16);
	glPopMatrix();

	// Right sphere
	glPushMatrix();
	glTranslatef(0.25f, 0.0f, 0.0f);
	gluSphere(quad, 0.16, 16, 16);
	glPopMatrix();

	// Bottom-left sphere
	glPushMatrix();
	glTranslatef(-0.15f, -0.18f, 0.0f);
	gluSphere(quad, 0.13, 16, 16);
	glPopMatrix();

	// Bottom-right sphere
	glPushMatrix();
	glTranslatef(0.15f, -0.18f, 0.0f);
	gluSphere(quad, 0.13, 16, 16);
	glPopMatrix();

	glDisable(GL_TEXTURE_2D);
	gluDeleteQuadric(quad);
	glPopMatrix();
}

void fly(float deltaTime) {
	if (!isFlying) return;

	flyTime += deltaTime;

	// Step 1: Move cloud into position
	if (cloudX < cloudTargetX) {
		cloudX += deltaTime * 2.0f;  // move speed
		if (cloudX > cloudTargetX) cloudX = cloudTargetX; // clamp
		return;
	}

	// ----------------------------
	// Step 2: Use jump animation to land on cloud
	// ----------------------------
	float jumpDurationFly = 2.0f;   // seconds
	float phase = flyTime / jumpDurationFly;

	if (phase < 0.25f) {
		// Phase 1: Drop arms down
		float t = phase / 0.25f;
		RArmAngleZ = -70.0f * t;
		LArmAngleZ = 70.0f * t;
		RKneeAngleX = LKneeAngleX = 0.0f;
		jumpOffsetY = 0.0f;  // start at ground
		return;
	}
	else if (phase < 0.45f) {
		// Phase 2: Bend knees
		float t = (phase - 0.25f) / 0.20f;
		RKneeAngleX = LKneeAngleX = 60.0f * t;
		RArmAngleZ = -70.0f;
		LArmAngleZ = 70.0f;
		jumpOffsetY = 0.0f;
		return;
	}
	else if (phase < 0.75f) {
		// Phase 3: Jump up
		float t = (phase - 0.45f) / 0.30f;
		jumpOffsetY = 1.0f * sinf(t * 3.14159f);  // arc above ground
		RKneeAngleX = LKneeAngleX = 60.0f * (1.0f - t);
		RArmAngleZ = -70.0f + 70.0f * t;
		LArmAngleZ = 70.0f - 70.0f * t;
		return;
	}
	else if (phase < 0.95f) {
		// Phase 4: Fall down
		float t = (phase - 0.75f) / 0.20f;
		// smooth approach to cloud top
		jumpOffsetY = (1.0f - t) * 1.0f + t * (cloudY + 0.8f);
		RKneeAngleX = LKneeAngleX = 30.0f * (1.0f - t);
		RArmAngleZ = 0.0f - 70.0f * t;
		LArmAngleZ = 0.0f + 70.0f * t;
		return;
	}
	else {
		// Phase 5: Recovery (standing on cloud)
		RKneeAngleX = LKneeAngleX = 0.0f;
		RArmAngleZ = LArmAngleZ = 0.0f;
		jumpOffsetY = cloudY + 0.8f;  // final position on cloud
	}

	// ----------------------------
	// Step 3: Pose after landing on cloud
	// ----------------------------
	float poseStart = jumpDurationFly;
	float poseDuration = 1.0f;
	float posePhase = (flyTime - poseStart) / poseDuration;
	if (posePhase > 1.0f) posePhase = 1.0f;

	// 1. Legs straight after landing
	LKneeAngleX = 0.0f;
	RKneeAngleX = 0.0f;

	// 2. Animate into final pose
	// Left leg ? outward like "/"
	LLegAngleX = (1.0f - posePhase) * 0.0f + posePhase * 50.0f;

	// Right leg ? ">" shape
	RLegAngleX = (1.0f - posePhase) * 0.0f + posePhase * -90.0f;
	RKneeAngleX = (1.0f - posePhase) * 0.0f + posePhase * 90.0f;

	// Right arm ? ">" shape
	RArmAngleY = (1.0f - posePhase) * 0.0f + posePhase * -40.0f;
	RArmAngleZ = (1.0f - posePhase) * 0.0f + posePhase * 35.0f;
	RForearmAngleY = (1.0f - posePhase) * 0.0f + posePhase * -50.0f;
	RForearmAngleZ = (1.0f - posePhase) * 0.0f + posePhase * 50.0f;
	RHandAngleZ = (1.0f - posePhase) * 0.0f + posePhase * -20.0f;
	RHandAngleX = (1.0f - posePhase) * 0.0f + posePhase * -90.0f;

	// Keep left arm stretched out for balance
	LArmAngleZ = (1.0f - posePhase) * 0.0f + posePhase * 40.0f;
	LArmAngleY = (1.0f - posePhase) * 0.0f + posePhase * -40.0f;

	y = (1.0f - posePhase) * 0.0f + posePhase * 70.0f;

	// Stay on top of cloud
	jumpOffsetY = cloudY + 0.8f;

	// ----------------------------
	// Step 4: Move forward then rotate around Y
	// ----------------------------
	// Only start orbiting once pose has finished
	float orbitStart = poseStart + poseDuration;

	if (flyTime > orbitStart) {
		flyRotate += deltaTime * 50.0f;  
		if (flyRotate >= 360.0f) {
			flyRotate = 0.0f;
			isFlying = false;   // stop after one full orbit
			flyTime = 0.0f;
		}
	}
}

void weaponAttack() {
	if (isWeaponAttacking) {
		attackTime += 0.1f;  // control speed

		// Phase 1: Arm forward
		if (attackTime < 10.0f) {
			LArmAngleY = fminf(LArmAngleY + 1.0f, 60.0f);
		}
		// Phase 2: Forearm forward
		else if (attackTime < 20.0f) {
			LForearmAngleY = fminf(LForearmAngleY + 1.0f, 40.0f);
		}
		// Phase 3: Hand swing down
		else if (attackTime < 30.0f) {
			LHandAngleX = fmaxf(LHandAngleX - 5.0f, -60.0f);
		}
		// End ? reset automatically
		else {
			isWeaponAttacking = false;
			resetToTPose();
		}
	}
}

void weaponSpin() {
	if (isWeaponSpinning) {
		LHandAngleX += spinSpeed;
		if (LHandAngleX >= 360.0f) LHandAngleX -= 360.0f;
	}
}

void updateAnimation(float deltaTime) {
	if (isWalking) walk(deltaTime);
	if (isRunning) run(deltaTime);
	if (isJumping) jump(deltaTime);
	if (isFlying) fly(deltaTime);
	if (isWeaponAttacking) weaponAttack();
	if (isWeaponSpinning) weaponSpin();
	if (isFlipping) flipAnim(deltaTime);

}

// ================= Manual Page Font/Text =================
void initFont(HDC hdc) {
	HFONT font;
	fontBase = glGenLists(96);  // ASCII 32–127
	font = CreateFont(
		-18, 0, 0, 0,
		FW_BOLD, FALSE, FALSE, FALSE,
		ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
		ANTIALIASED_QUALITY, FF_DONTCARE | DEFAULT_PITCH,
		"Courier New"
	);
	SelectObject(hdc, font);
	wglUseFontBitmaps(hdc, 32, 96, fontBase);
}

void glPrint(const char* text, int x, int y, float r, float g, float b) {
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, 800, 0, 600); // adjust to window size

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glDisable(GL_LIGHTING);
	glDisable(GL_DEPTH_TEST);

	glColor3f(r, g, b);   // use given color
	glRasterPos2i(x, y);

	glPushAttrib(GL_LIST_BIT);
	glListBase(fontBase - 32);
	glCallLists((GLsizei)strlen(text), GL_UNSIGNED_BYTE, text);
	glPopAttrib();

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);

	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
}

void drawManualPage() {
	int startY = 560;
	int lineHeight = 20;
	int col1X = 50;
	int col2X = 270;
	int y = startY;

	auto printLine = [&](const char* key, const char* desc, int y,
		float kr, float kg, float kb, float dr, float dg, float db) {
			glPrint(key, col1X, y, kr, kg, kb);
			glPrint(desc, col2X, y, dr, dg, db);
		};

	// --- Page 0 ---
	if (manualPage == 0) {
		glPrint("Camera Controls", col1X, y, 1, 1, 0); y -= lineHeight;
		printLine("Mouse Drag", "Rotate camera", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("Mouse Scroll", "Zoom in/out", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("[P]", "Toggle Projection", y, 0, 1, 1, 1, 1, 1); y -= (lineHeight * 2);

		glPrint("Light Controls", col1X, y, 1, 1, 0); y -= lineHeight;
		printLine("[ , ] ", "Rotate light", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("Note:", "Yellow sphere = light", y, 0, 1, 0, 1, 1, 1); y -= (lineHeight * 2);

		glPrint("Arm Animations", col1X, y, 1, 1, 0); y -= lineHeight;
		printLine("[3]/[4]", "Right/Left Arm", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("[5]/[6]", "Right/Left Forearm", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("SHIFT + UP/DOWN", "Raise/lower", y, 0, 1, 0, 1, 1, 1); y -= lineHeight;
		printLine("CTRL + UP/DOWN", "Swing sideways", y, 0, 1, 0, 1, 1, 1); y -= (lineHeight * 2);

		glPrint("Hand & Fingers", col1X, y, 1, 1, 0); y -= lineHeight;
		printLine("[7]/[8]", "Right/Left Hand", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("SHIFT + UP/DOWN", "Twist Hand", y, 0, 1, 0, 1, 1, 1); y -= lineHeight;
		printLine("CTRL + UP/DOWN", "Tilt hand", y, 0, 1, 0, 1, 1, 1); y -= lineHeight;
		printLine("[9]/[0]", "Right/Left Fingers", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("SHIFT + UP/DOWN", "Bend fingers", y, 0, 1, 0, 1, 1, 1); y -= (lineHeight * 2);

		glPrint("Leg Animations", col1X, y, 1, 1, 0); y -= lineHeight;
		printLine("[1]/[2]", "Right/Left Leg", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("SHIFT + UP/DOWN/L/R", "Move legs", y, 0, 1, 0, 1, 1, 1); y -= lineHeight;
		printLine("CTRL + UP/DOWN/L/R", "Bend/Twist knees", y, 0, 1, 0, 1, 1, 1); y -= lineHeight;

		glPrint("Press [N] for next page", col1X, 40, 1, 0, 0); // green note
	}

	// --- Page 1 ---
	else if (manualPage == 1) {
		glPrint("Whole Body", col1X, y, 1, 1, 0); y -= lineHeight;
		printLine(",/.", "Rotate whole model", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("[W]", "Toggle Walk", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("[Q]", "Toggle Run", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("[E]", "Jump", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("[C]", "Flip", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("[R]", "Fly Mode", y, 0, 1, 1, 1, 1, 1); y -= (lineHeight * 2);

		glPrint("Weapon Controls", col1X, y, 1, 1, 0); y -= lineHeight;
		printLine("[T]", "Attack", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("[Y]", "Spin", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("[A],[S]/[D],[F]", "Z/Y axis", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("[Z]", "Increase weapon size", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("[X]", "Decrease weapon size", y, 0, 1, 1, 1, 1, 1); y -= (lineHeight * 2);

		glPrint("Cloth Texture", col1X, y, 1, 1, 0); y -= lineHeight;
		printLine("-/+", "Previous/Next Texture", y, 0, 1, 1, 1, 1, 1); y -= (lineHeight * 2);

		glPrint("Reset & Help", col1X, y, 1, 1, 0); y -= lineHeight;
		printLine("[Spacebar]", "Reset All", y, 0, 1, 1, 1, 1, 1); y -= lineHeight;
		printLine("[H]", "Show/Hide manual", y, 0, 1, 1, 1, 1, 1); y -= (lineHeight * 2);

		glPrint("Press [B] for back", col1X, 40, 1, 0, 0);


	}
}

void display()
{
	glClearColor(.0f, .0f, .0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glEnable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	if (showManual) {
		// --- Manual Page Mode ---
		drawManualPage();
	}
	else {
		// --- Normal Model Mode ---
		setupCamera();
		setupLight();

		glPushMatrix();
		if (isFlying) {
			glRotatef(flyRotate, 0, 1, 0);
			glTranslatef(orbitRadius, 0.0f, 0.0f);
		}

		// Draw cloud
		drawCloud();
		glTranslatef(0.0f, jumpOffsetY, 0.0f);
		glRotatef(flipRotX, 1, 0, 0);
		glRotatef(flyRotation, 0, 1, 0);
		glRotatef(y, 0, 1, 0);

		head();
		body();
		leftArm();
		rightArm();
		rightLeg();
		leftLeg();
		cloth();

		glPopMatrix();
	}

	glFlush();
}
//--------------------------------------------------------------------

void initOpenGL() {
	glEnable(GL_DEPTH_TEST);   // Enable depth buffering
	glEnable(GL_LIGHTING);     // Enable lighting system
	glEnable(GL_LIGHT0);       // Enable Light #0
	glEnable(GL_LIGHT1);   // Enable second light

	glEnable(GL_NORMALIZE);    // Auto-normalize normals
	glEnable(GL_COLOR_MATERIAL);
	glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
	glShadeModel(GL_SMOOTH);   // Smooth shading

	// Light properties
	GLfloat lightPos[] = { 0.0f, 2.0f, 2.0f, 1.0f }; // above & in front
	GLfloat lightAmbient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	GLfloat lightDiffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
	GLfloat lightSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };

	glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
	glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
	glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);


	// Material properties
	GLfloat matAmbient[] = { 0.3f, 0.3f, 0.3f, 1.0f };
	GLfloat matDiffuse[] = { 0.8f, 0.5f, 0.5f, 1.0f };
	GLfloat matSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	GLfloat matShininess[] = { 50.0f };

	glMaterialfv(GL_FRONT, GL_AMBIENT, matAmbient);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, matDiffuse);
	glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
	glMaterialfv(GL_FRONT, GL_SHININESS, matShininess);
	glFrontFace(GL_CW);
	glDisable(GL_CULL_FACE);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow)
{
	WNDCLASSEX wc;
	ZeroMemory(&wc, sizeof(WNDCLASSEX));

	wc.cbSize = sizeof(WNDCLASSEX);
	wc.hInstance = GetModuleHandle(NULL);
	wc.lpfnWndProc = WindowProcedure;
	wc.lpszClassName = WINDOW_TITLE;
	wc.style = CS_HREDRAW | CS_VREDRAW;

	if (!RegisterClassEx(&wc)) return false;

	HWND hWnd = CreateWindow(WINDOW_TITLE, WINDOW_TITLE, WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT, 800, 600,
		NULL, NULL, wc.hInstance, NULL);

	//--------------------------------
//	Initialize window for OpenGL
//--------------------------------

	HDC hdc = GetDC(hWnd);

	if (!initPixelFormat(hdc)) return 0;

	HGLRC hglrc = wglCreateContext(hdc);
	if (!wglMakeCurrent(hdc, hglrc)) return 0;

	// --- Initialize Font for Manual Page ---
	initFont(hdc);

	// Setup projection once
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(60.0, 800.0 / 600.0, 0.1, 100.0);
	glMatrixMode(GL_MODELVIEW);

	//--------------------------------
	//	End initialization
	//--------------------------------

	ShowWindow(hWnd, nCmdShow);

	initOpenGL();
	loadTextures();

	MSG msg;
	ZeroMemory(&msg, sizeof(msg));

	while (true)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT) break;

			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		static DWORD lastTick = GetTickCount();
		DWORD currentTick = GetTickCount();
		float deltaTime = (currentTick - lastTick) / 1000.0f;
		lastTick = currentTick;

		updateAnimation(deltaTime);
		display();

		SwapBuffers(hdc);
	}

	UnregisterClass(WINDOW_TITLE, wc.hInstance);

	return true;
}
//--------------------------------------------------------------------
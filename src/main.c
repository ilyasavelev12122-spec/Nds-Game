sceGuStart(GU_DIRECT, list);
sceGuClearColor(0xFF00FF00); // зелёный фон
sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);

sceGumMatrixMode(GU_PROJECTION);
sceGumLoadIdentity();
sceGumOrtho(0, SCR_WIDTH, SCR_HEIGHT, 0, -1, 1);
sceGumMatrixMode(GU_VIEW);
sceGumLoadIdentity();
sceGumMatrixMode(GU_MODEL);
sceGumLoadIdentity();

sceGuDisable(GU_CULL_FACE);
sceGuDisable(GU_DEPTH_TEST);
sceGuDisable(GU_TEXTURE_2D);

struct Vertex { unsigned int color; float x, y, z; };
struct Vertex *v = (struct Vertex*)sceGuGetMemory(4 * sizeof(struct Vertex));
int x0 = 0, y0 = 0, x1 = SCR_WIDTH, y1 = SCR_HEIGHT;
v[0].color = 0xFFFF00FF; v[0].x = x0; v[0].y = y0; v[0].z = 0;
v[1].color = 0xFFFF00FF; v[1].x = x1; v[1].y = y0; v[1].z = 0;
v[2].color = 0xFFFF00FF; v[2].x = x0; v[2].y = y1; v[2].z = 0;
v[3].color = 0xFFFF00FF; v[3].x = x1; v[3].y = y1; v[3].z = 0;

sceGuDrawArray(GU_TRIANGLE_STRIP, GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D, 4, 0, v);

sceGuFinish();
sceGuSync(0, 0);
sceDisplayWaitVblankStart();
sceGuSwapBuffers();

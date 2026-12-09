#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspgu.h>
#include <pspgum.h>

PSP_MODULE_INFO("RedSquare", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

#define BUF_WIDTH 512
#define SCR_WIDTH 480
#define SCR_HEIGHT 272

static unsigned int __attribute__((aligned(16))) list[262144];
static unsigned int __attribute__((aligned(16))) framebuffer[BUF_WIDTH * SCR_HEIGHT];

int main(int argc, char *argv[]) {
    // Инициализация GU
    sceGuInit();
    sceGuStart(GU_DIRECT, list);

    // Настройка буферов
    sceGuDrawBuffer(GU_PSM_8888, (void*)0, BUF_WIDTH);
    sceGuDispBuffer(SCR_WIDTH, SCR_HEIGHT, (void*)0x88000, BUF_WIDTH);
    sceGuDepthBuffer((void*)0x110000, BUF_WIDTH);

    sceGuOffset(2048 - (SCR_WIDTH / 2), 2048 - (SCR_HEIGHT / 2));
    sceGuViewport(2048, 2048, SCR_WIDTH, SCR_HEIGHT);
    sceGuDepthRange(0xc350, 0xffff);

    sceGuScissor(0, 0, SCR_WIDTH, SCR_HEIGHT);
    sceGuEnable(GU_SCISSOR_TEST);

    sceGuDepthFunc(GU_GEQUAL);
    sceGuEnable(GU_DEPTH_TEST);
    sceGuFrontFace(GU_CW);
    sceGuShadeModel(GU_SMOOTH);
    sceGuEnable(GU_CULL_FACE);

    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuDisplay(GU_TRUE);

    while (1) {
        sceGuStart(GU_DIRECT, list);

        // Очистка экрана в чёрный
        sceGuClearColor(0xFF000000);
        sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);

        // Ортографическая проекция 2D
        sceGumMatrixMode(GU_PROJECTION);
        sceGumLoadIdentity();
        sceGumOrtho(0, SCR_WIDTH, SCR_HEIGHT, 0, -1, 1);

        sceGumMatrixMode(GU_VIEW);
        sceGumLoadIdentity();

        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();

        // Красный квадрат 100x100 в центре
        {
            struct Vertex {
                unsigned int color;
                float x, y, z;
            };

            struct Vertex *vertices = (struct Vertex*)sceGuGetMemory(4 * sizeof(struct Vertex));
            int x0 = SCR_WIDTH / 2 - 50;
            int y0 = SCR_HEIGHT / 2 - 50;
            int x1 = SCR_WIDTH / 2 + 50;
            int y1 = SCR_HEIGHT / 2 + 50;

            vertices[0].color = 0xFF0000FF; vertices[0].x = x0; vertices[0].y = y0; vertices[0].z = 0;
            vertices[1].color = 0xFF0000FF; vertices[1].x = x1; vertices[1].y = y0; vertices[1].z = 0;
            vertices[2].color = 0xFF0000FF; vertices[2].x = x0; vertices[2].y = y1; vertices[2].z = 0;
            vertices[3].color = 0xFF0000FF; vertices[3].x = x1; vertices[3].y = y1; vertices[3].z = 0;

            sceGuDisable(GU_TEXTURE_2D);
            sceGuDrawArray(GU_TRIANGLE_STRIP,
                GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D,
                4, 0, vertices);
        }

        sceGuFinish();
        sceGuSync(0, 0);
        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }

    sceGuTerm();
    sceKernelExitGame();
    return 0;
}

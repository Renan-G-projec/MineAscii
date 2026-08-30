// Ad Maiorem Dei Gloriam!

#include "engine.h"

int8_t engine_init(Engine *engine) {
    if (!glfwInit()) {
        printf("Error initializing GLFW.\nExiting...\n");
        return -1;
    };
    
    glfwWindowHint(GLFW_VISIBLE, GL_FALSE);
    engine->window = glfwCreateWindow(WINDOW_MODE_WIDTH, WINDOW_MODE_HEIGHT, "Hello, window! - AMDG", NULL, NULL);
    glfwMakeContextCurrent(engine->window);
    gladLoadGL();

    engine->keyboardContext = keyboardctx_create();
    keyboardctx_bindwindowctx(&engine->keyboardContext, engine->window);

    engine->asciirenderer = asciirenderer_init(WINDOW_MODE_WIDTH, WINDOW_MODE_HEIGHT);

    glActiveTexture(0);
    engine->globalAtlas = texture_create();
    texture_load_png(engine->globalAtlas, "assets/textures/atlas.png");
    
    engine->world = world_create(193384);
    engine->player = player_create(&engine->keyboardContext, &engine->world);
    player_set_position(&engine->player, (vec3){5.0f, CHUNK_HEIGHT, 1.f});


    glEnable(GL_DEPTH_TEST);
    return 0;
}

static void engine_update(Engine *engine) {
    keyboardctx_update(&engine->keyboardContext);
    player_update(&engine->player);

    if (keyboardctx_isKeyPressed(&engine->keyboardContext, 'X')) glfwSetWindowShouldClose(engine->window, GLFW_TRUE);
}

static void engine_render(Engine *engine) {
    glfwPollEvents();
    glClearColor(SKY_COLOR);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    world_draw(&engine->world);
    
    player_send_camera_matrix(&engine->player, engine->world.shader);

    texture_bind(engine->globalAtlas);

    player_draw(&engine->player);
    glfwSwapBuffers(engine->window);

    asciirenderer_render(&engine->asciirenderer);
}

void engine_start_gameloop(Engine *engine) {
    glfwSwapInterval(1);
    while (!glfwWindowShouldClose(engine->window)) {
        engine_update(engine);
        engine_render(engine);
    }
}

void engine_destroy(Engine *engine) {
    world_destroy(&engine->world);
    player_destroy(&engine->player);
    asciirenderer_destroy(&engine->asciirenderer);
    keyboardctx_destroy(&engine->keyboardContext);
    glfwDestroyWindow(engine->window);
    glfwTerminate();
}

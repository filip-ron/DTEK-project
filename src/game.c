//Add check so that spike_count can't exceed MAX_SPIKES, and cannot be lower than 0
while (1) {
    // Read input

    // Update camera
    state.camera_x += SCROLL_SPEED;

    // Update player movement
    player_update(...);

    // Check collisions
    collision_update(...);

    // Render frame
    graphics_render(&state);
    graphics_swap_buffers();
}
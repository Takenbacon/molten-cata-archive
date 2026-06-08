DELETE FROM spell_script_names WHERE spell_id IN (78100,92407,92408,92409); -- Sonic Breath

DELETE FROM waypoint_data WHERE id = 4144200;
DELETE FROM waypoint_spline_data WHERE c_entry = 41442;
INSERT INTO waypoint_spline_data (c_entry, path_id, wp_id, position_x, position_y, position_z) VALUES
(41442, 1, 0, 386.094, -314.484, 137.624),
(41442, 1, 1, 387.687, -251.759, 129.786),
(41442, 1, 2, 337.967, -225.78, 122.211),
(41442, 1, 3, 261.698, -224.221, 106.788);

extends Node3D 
# controlling the backrooms level

@onready var locked_door_popup: Control = $CanvasLayer/LockedDoorPopup

var ending_started: bool = false

@onready var eren_spawn: Marker3D = $ErenSpawn
# once backrooms are ready then find the marker 3d spawner

@onready var entity_spawn: Marker3D = $EntitySpawn
# find the marker where the entity will spawn


var eren_scene = preload("res://Scenes/Player/eren.tscn")
# loading the blueprint of character

var entity_scene = preload("res://Scenes/Entity/entity.tscn")
# loading the blueprint of entity


func _ready():
	spawn_player()
	spawn_entity()
	_ready_navigation_check()
	#$CanvasLayer/LockedDoorPopup.hide()
	
# creating the actual instances


func spawn_player():
	var eren = eren_scene.instantiate()

	add_child(eren)

	eren.global_transform = eren_spawn.global_transform
# copies the marker's position + rotation onto character


func spawn_entity():
	var entity = entity_scene.instantiate()

	add_child(entity)

	entity.global_transform = entity_spawn.global_transform
# copies EntitySpawn position + rotation onto entity


# debug function to check if navigation polygons were baked
func _ready_navigation_check():
	var nav_mesh = $NavigationRegion3D.navigation_mesh

	if nav_mesh == null:
		print("NO NAVIGATION MESH RESOURCE")
		return

	print("BAKED POLYGONS: ", nav_mesh.get_polygon_count())
	print("BAKED VERTICES: ", nav_mesh.get_vertices().size())





# ending door
func show_locked_door_popup(collected: int, required: int):
	if ending_started:
		return

	var message_label: Label = $CanvasLayer/LockedDoorPopup/PanelContainer/Label

	message_label.text = "YOU NEED ALL THREE KEYS TO ESCAPE\nKeys collected: %d/%d" % [collected, required]

	locked_door_popup.show()

	await get_tree().create_timer(2.5).timeout

	if is_instance_valid(locked_door_popup):
		locked_door_popup.hide()


func start_ending_cinematic():
	if ending_started:
		return

	ending_started = true

	# Release the mouse before switching to the cinematic
	Input.mouse_mode = Input.MOUSE_MODE_VISIBLE

	# Switch from Backrooms gameplay to the ending scene
	get_tree().change_scene_to_file("res://Scenes/Cinematics/ending.tscn")
	
	
	

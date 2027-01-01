extends Node3D

const PORT = 39731
const PANEL = preload("res://models/Panel.glb")
const PILLAR = preload("res://models/Pillar.glb")
const GUN = preload("res://models/Rifle.glb")
const RUNNER = preload("res://models/Runner.glb")
const MINT = Color("40ffd7")
const INK = Color("10192c")
var args = OS.get_cmdline_user_args()
var server = "--server" in args or OS.get_executable_path().get_file().to_lower() == "arenaserver.exe"
var smoke = "--smoke" in args
var probe = "--probe" in args
var late = "--late" in args
var online = false
var menu = true
var slots = {}
var actors = []
var pieces = []
var links = []
var health = []
var debris = []
var camera = Camera3D.new()
var weapon = GUN.instantiate()
var canvas = CanvasLayer.new()
var splash = Control.new()
var hud = Control.new()
var info: Label
var stats: Label
var center: Label
var angle = Vector2.ZERO
var stage = 0
var frames = 0
var finish = 0
var target = -1
var root_id = -1
var local_slot = -1
var started = Time.get_ticks_msec()
var connected = false
var received=false
var signs=[]
var address = "127.0.0.1"
var materials = {}
var shot_sound = AudioStreamPlayer.new()
var impact_sound = AudioStreamPlayer.new()
var last_delay=0

func effect(player, duration, frequency, grit):
	var wave=AudioStreamWAV.new()
	wave.mix_rate=22050
	wave.format=AudioStreamWAV.FORMAT_16_BITS
	var samples=PackedByteArray()
	var count=int(wave.mix_rate*duration)
	samples.resize(count*2)
	var noise=RandomNumberGenerator.new()
	noise.seed=73
	var rumble=0.0
	for j in count:
		var t=float(j)/count
		rumble=lerpf(rumble,noise.randf_range(-1,1),grit)
		var value=exp(-6*t)*(rumble+0.37*sin(TAU*frequency*t*duration*(1-0.42*t)))
		samples.encode_s16(j*2,int(19500*value))
	wave.data=samples
	player.stream=wave
	player.volume_db=-9
	add_child(player)

func box(parent, pos, size, color):
	var mesh = MeshInstance3D.new()
	mesh.mesh = BoxMesh.new()
	mesh.mesh.size = size
	if not materials.has(color):
		var mat = StandardMaterial3D.new()
		mat.albedo_color = color
		mat.roughness = 0.68
		materials[color] = mat
	mesh.material_override = materials[color]
	parent.add_child(mesh)
	mesh.position = pos
	return mesh

func collider(obj, size):
	var c = CollisionShape3D.new()
	c.shape = BoxShape3D.new()
	c.shape.size = size
	obj.add_child(c)

func block(pos, size, hp, color = INK, support = -1, model = null):
	var obj = StaticBody3D.new()
	add_child(obj)
	obj.position = pos
	collider(obj,size)
	if model:
		obj.add_child(model.instantiate())
	else:
		box(obj,Vector3.ZERO,size,color)
	if hp < 0:
		return -1
	var index = pieces.size()
	obj.set_meta("part",index)
	obj.set_meta("size",size)
	pieces.append(obj)
	health.append(hp)
	links.append(support)
	return index

func build():
	var env = Environment.new()
	env.background_mode = Environment.BG_COLOR
	env.background_color = Color("87c8e6")
	env.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	env.ambient_light_color = Color("d9ecff")
	env.ambient_light_energy = 0.46
	env.tonemap_mode = Environment.TONE_MAPPER_FILMIC
	camera.environment = env
	var sun = DirectionalLight3D.new()
	add_child(sun)
	sun.rotation_degrees = Vector3(-54,-32,0)
	sun.light_energy = 0.52
	sun.shadow_enabled = true
	block(Vector3(0,-0.2,0),Vector3(36,0.4,36),-1,Color("435270"))
	for j in range(-8,9):
		box(self,Vector3(j*2,0.003,0),Vector3(0.018,0.004,36),Color("7589a0"))
		box(self,Vector3(0,0.003,j*2),Vector3(36,0.004,0.018),Color("7589a0"))
	for side in [-1,1]:
		for k in range(-7,8):
			var h = 5.0 + (k*k*7+33+k*side)%14
			box(self,Vector3(k*4,h/2,side*27),Vector3(3.7,h,5),Color("7294ae"))
			box(self,Vector3(side*27,h/2,k*4),Vector3(5,h,3.7),Color("94aabe"))
		for axis in [Vector3.RIGHT,Vector3.BACK]:
			var dims = Vector3(36,2,36)-axis*35.5
			block(axis*side*18+Vector3.UP,dims,-1)
			box(self,axis*side*18+Vector3.UP*2,dims*Vector3(1,0.045,1),MINT)
		var x = side*3.0
		var pillar = block(Vector3(x,1.5,0),Vector3(0.84,3,0.84),9,INK,-1,PILLAR)
		if side == 1:
			root_id = pillar
		var deck = block(Vector3(x,3.15,0),Vector3(5.99,0.3,6),12,INK,pillar)
		block(Vector3(x,6.45,0),Vector3(5.99,0.3,6),12,INK,deck)
		for face in [-1,1]:
			for i in range(-2,3):
				var p = Vector3(x+i*1.2,1.5,face*2.85)
				var id = block(p,Vector3(1.2,3,0.28),3,INK,-1,PANEL)
				if side==1 and face==1 and i==0:
					target=id
					box(pieces[id],Vector3(0,0,0.149),Vector3(0.52,0.52,0.025),MINT).rotation.z=PI/4
				if i%2==0:
					block(p+Vector3.UP*3.3,Vector3(1.2,3,0.28),3,INK,deck,PANEL)
		for j in range(11):
			block(Vector3(side*6.9,0.15*(j+1),5-j*0.55),Vector3(1.8,0.3*(j+1),0.55),6,Color("2b4461"))
		for j in range(7):
			box(self,Vector3(3+side*0.84,0.012,4+j*1.25),Vector3(0.08,0.02,0.7),MINT)
		var signboard = Label3D.new()
		add_child(signboard)
		signboard.text = "F R A C T U R E   /   0 1"
		signboard.position = Vector3(0,7.24,side*2.81)

		signboard.font_size = 78
		signboard.outline_size = 0
		signboard.modulate=MINT
		signboard.rotation.y = 0 if side>0 else PI
		var backing=box(self,Vector3(0,7.24,side*2.7),Vector3(10,1.04,0.15),INK)
		signboard.pixel_size = 0.008
		signs.append(signboard)
		signs.append(backing)

func fracture(i):
	if health[i]<0:
		return
	health[i]=-1
	var obj = pieces[i]
	obj.visible=false
	obj.collision_layer=0
	if obj.get_meta("size").x>5:
		for sign_node in signs:
			sign_node.hide()
	if not server and (not online or received):
		if not menu and not impact_sound.playing:
			impact_sound.play()
		var body = RigidBody3D.new()
		add_child(body)
		body.position = obj.position
		body.collision_layer=0
		body.collision_mask=1
		var size = obj.get_meta("size")
		collider(body,size*0.88)
		var visual = obj.get_child(1).duplicate()
		body.add_child(visual)
		body.angular_velocity=Vector3(0.33,0.2,0.45)
		body.linear_velocity=Vector3(0.34,-1,-1.6)
		debris.append(body)
		if debris.size()>24:
			var old = debris.pop_front()
			if is_instance_valid(old):
				old.queue_free()
		get_tree().create_timer(2.5).timeout.connect(body.queue_free)
	for j in range(i+1,links.size()):
		if links[j]==i:
			fracture(j)

func spawn(i):
	var body = CharacterBody3D.new()
	add_child(body)
	collider(body,Vector3(0.58,1.8,0.58))
	body.collision_layer=2
	body.collision_mask=1
	body.set_meta("runner",i)
	var skin = RUNNER.instantiate()
	body.add_child(skin)
	skin.position.y=-0.9
	actors.append({"body":body,"skin":skin,"hp":100,"kills":0,"mag":24,"delay":0,"reload":0,"marker":0,"look":Vector2.ZERO,"keys":0,"last":0})
	respawn(i)

func respawn(i):
	var a=actors[i]
	a.body.position=Vector3(3,0.91,11 if i==0 else -11)
	a.body.velocity=Vector3.ZERO
	a.hp=100
	a.mag=24
	a.reload=0
	a.delay=0

func simulate(i,dt):
	var a=actors[i]
	var body: CharacterBody3D=a.body
	var k:int=a.keys
	var motion=Vector3(int(bool(k&8))-int(bool(k&4)),0,int(bool(k&2))-int(bool(k&1))).normalized().rotated(Vector3.UP,a.look.x)
	motion*=8.1 if k&32 else 5.4
	body.velocity.x=motion.x
	body.velocity.z=motion.z
	body.velocity.y-=20*dt
	if body.is_on_floor() and k&16:
		body.velocity.y=7.4
	# Lift only when the next step is blocked and there is clearance.
	var stride=Vector3(motion.x,0,motion.z)*dt
	if body.is_on_floor() and stride.length()>0 and body.test_move(body.transform,stride):
		var lift=Vector3.UP*0.315
		if not body.test_move(body.transform,lift) and not body.test_move(body.transform.translated(lift),stride):
			body.position+=lift
	body.move_and_slide()
	a.delay=maxi(0,a.delay-1)
	a.marker=maxi(0,a.marker-1)
	if a.reload>0:
		a.reload-=1
		if a.reload==0:
			a.mag=24
	elif a.mag==0 or (k&128 and a.mag<24):
		a.reload=90
	elif k&64 and a.delay==0:
		a.mag-=1
		a.delay=7
		var eye=body.position+Vector3.UP*0.65
		var dir=Vector3.FORWARD.rotated(Vector3.RIGHT,a.look.y).rotated(Vector3.UP,a.look.x)
		var query=PhysicsRayQueryParameters3D.create(eye,eye+dir*65,3,[body.get_rid()])
		var hit=get_world_3d().direct_space_state.intersect_ray(query)
		if hit:
			if hit.collider.has_meta("part"):
				var id=hit.collider.get_meta("part")
				health[id]-=1
				a.marker=5
				if health[id]==0:
					fracture(id)
			elif hit.collider.has_meta("runner"):
				var victim=hit.collider.get_meta("runner")
				actors[victim].hp-=25
				a.marker=5
				if actors[victim].hp<=0:
					a.kills+=1
					respawn(victim)

func text_at(parent, xy, msg, size, tint=Color.WHITE):
	var label=Label.new()
	parent.add_child(label)
	label.position=xy
	label.text=msg
	label.add_theme_font_size_override("font_size",size)
	label.add_theme_color_override("font_color",tint)
	label.add_theme_color_override("font_shadow_color",Color.TRANSPARENT if tint==INK else Color(0,0,0,0.35))
	label.add_theme_constant_override("shadow_offset_y",2)
	return label

func plate(parent, rect, color):
	var c=ColorRect.new()
	parent.add_child(c)
	c.position=rect.position
	c.size=rect.size
	c.color=color

func ui():
	add_child(canvas)
	canvas.add_child(splash)
	canvas.add_child(hud)
	plate(splash,Rect2(56,68,478,585),Color("10192c"))
	plate(splash,Rect2(56,68,478,7),MINT)
	text_at(splash,Vector2(96,119),"01    /    SOLSTICE PAVILION",19,MINT)
	text_at(splash,Vector2(91,173),"FRACTURE",68)
	text_at(splash,Vector2(91,249),"ARENA",68,Color("ff8447"))
	plate(splash,Rect2(96,384,398,64),MINT)
	text_at(splash,Vector2(112,401),"ENTER      Breach training",21,INK)
	text_at(splash,Vector2(112,475),"J                Join local server",20)
	text_at(splash,Vector2(112,562),"ESC           Exit",19,Color("b9cadf"))
	plate(hud,Rect2(30,25,576,54),INK)
	plate(hud,Rect2(30,644,1220,51),INK)
	info=text_at(hud,Vector2(48,37),"",20,MINT)
	stats=text_at(hud,Vector2(48,656),"",19)
	center=text_at(hud,Vector2(630,339),"+",27)
	text_at(hud,Vector2(625,658),"WASD   /   SHIFT    SPACE    LMB FIRE    RMB AIM    R RELOAD    F5 RESET",16)
	hud.hide()

func play(slot):
	local_slot=slot
	menu=false
	if not server:
		splash.hide()
		hud.show()
		weapon.show()
		if not smoke and not probe and not late and not "--preview" in args:
			Input.mouse_mode=Input.MOUSE_MODE_CAPTURED
	angle=Vector2(PI if slot==1 else 0,0)
	for i in 2:
		actors[i].skin.visible=i!=slot

func _ready():
	build()
	for i in 2:
		spawn(i)
		actors[i].body.collision_layer=0
		actors[i].body.hide()
	add_child(camera)
	camera.current=true
	camera.position=Vector3(11,7,15)
	camera.look_at(Vector3(-6,3,0))
	camera.fov=76
	camera.near=0.035
	camera.add_child(weapon)
	weapon.hide()
	if not server:
		effect(shot_sound,0.24,182.0,0.83)
		effect(impact_sound,0.93,74.0,0.21)
		ui()
	if server:
		for unused in [shot_sound,impact_sound,splash,hud,canvas]:
			unused.free()
		var peer=ENetMultiplayerPeer.new()
		if peer.create_server(PORT,2)!=OK:
			get_tree().quit(2)
			return
		multiplayer.peer_connected.connect(join)
		multiplayer.peer_disconnected.connect(leave)
		multiplayer.multiplayer_peer=peer
		print("READY UDP ",PORT)
	elif probe or late or args.has("--join"):
		if args.has("--join") and args.find("--join")+1<args.size():
			address=args[args.find("--join")+1]
		connect_game()
	elif smoke or get_tree().has_meta("retry"):
		get_tree().remove_meta("retry")
		play(0)

func connect_game():
	var peer=ENetMultiplayerPeer.new()
	if peer.create_client(address,PORT)!=OK:
		get_tree().quit(3)
		return
	online=true
	splash.hide()
	hud.show()
	info.text="CONNECTING    /    "+address
	multiplayer.connection_failed.connect(disconnect_game)
	multiplayer.server_disconnected.connect(disconnect_game)
	multiplayer.multiplayer_peer=peer

func disconnect_game():
	connected=false
	info.text="SERVER OFFLINE    /    ESC to return"
	if probe or late:
		get_tree().quit(4)

func join(id):
	var slot=1 if slots.values().has(0) else 0
	slots[id]=slot
	respawn(slot)
	var a=actors[slot]
	a.keys=0
	a.kills=0
	a.body.collision_layer=2
	welcome.rpc_id(id,slot)

func leave(id):
	if slots.has(id):
		actors[slots[id]].body.collision_layer=0
		slots.erase(id)

@rpc("authority","call_remote","reliable")
func welcome(slot:int):
	connected=true
	play(slot)

@rpc("any_peer","call_remote","unreliable_ordered")
func control(keys:int,look:Vector2):
	var id=multiplayer.get_remote_sender_id()
	if not server or not slots.has(id) or not look.is_finite():
		return
	var a=actors[slots[id]]
	a.keys=keys&255
	a.look=Vector2(wrapf(look.x,-PI,PI),clampf(look.y,-1.5,1.5))
	a.last=frames

@rpc("authority","call_remote","unreliable_ordered")
func snapshot(states:Array,life:PackedInt32Array):
	if not connected:
		return
	for i in life.size():
		if life[i]<0 and health[i]>=0:
			fracture(i)
		health[i]=life[i]
	for i in 2:
		var a=actors[i]
		var s=states[i]
		a.body.visible=s[0]
		a.body.position=s[1]
		a.skin.rotation.y=s[2]
		a.hp=s[3]
		a.kills=s[4]
		a.mag=s[5]
		a.reload=s[6]
		a.delay=s[7]
		a.marker=s[8]
	received=true
	if late and life[target]<0 and life[root_id+1]<0 and states[0][0] and states[1][0]:
		print("PASS late join and two players")
		get_tree().quit(0)

func _input(event):
	if server:
		return
	if event is InputEventMouseMotion and not menu and Input.mouse_mode==Input.MOUSE_MODE_CAPTURED:
		angle.x-=event.relative.x*0.0022
		angle.y=clampf(angle.y-event.relative.y*0.0022,-1.5,1.5)
	if event is InputEventKey and event.pressed and not event.echo:
		if event.keycode==KEY_ESCAPE:
			if menu and not online:
				get_tree().quit()
			else:
				Input.mouse_mode=Input.MOUSE_MODE_VISIBLE
				multiplayer.multiplayer_peer=OfflineMultiplayerPeer.new()
				get_tree().reload_current_scene()
		elif menu and not online:
			if event.keycode==KEY_ENTER:
				play(0)
			elif event.keycode==KEY_J:
				connect_game()
		elif event.keycode==KEY_F5 and not online:
			get_tree().set_meta("retry",true)
			get_tree().reload_current_scene()

func read_keys():
	if smoke or probe:
		return [64,1,64,0][stage]
	if late:
		return 0
	var k=0
	var buttons=[KEY_W,KEY_S,KEY_A,KEY_D,KEY_SPACE,KEY_SHIFT,KEY_NONE,KEY_R]
	for i in 8:
		if i!=6 and Input.is_physical_key_pressed(buttons[i]):
			k|=1<<i
	if Input.is_mouse_button_pressed(MOUSE_BUTTON_LEFT):
		k|=64
	return k

func _physics_process(dt):
	if (probe or late or smoke) and Time.get_ticks_msec()-started>25000:
		print("FAIL timeout ",stage)
		get_tree().quit(5)
		return
	if server:
		frames+=1
		for i in slots.values():
			if frames-actors[i].last>12:
				actors[i].keys=0
			simulate(i,dt)
		if frames%2==0 and slots.size()>0:
			var states=[]
			for i in 2:
				var a=actors[i]
				states.append([slots.values().has(i),a.body.position,a.look.x,a.hp,a.kills,a.mag,a.reload,a.delay,a.marker])
			snapshot.rpc(states,PackedInt32Array(health))
		return
	if menu or (online and not connected):
		return
	frames+=1
	var a=actors[local_slot]
	var keys=read_keys()
	if online:
		control.rpc_id(1,keys,angle)
	else:
		a.keys=keys
		a.look=angle
		simulate(0,dt)
	if a.delay>last_delay:
		shot_sound.play()
	last_delay=a.delay
	var p=a.body.position
	if stage==0 and health[target]<0:
		stage=1
	if stage==1 and p.z<2.7 and p.z>1.45 and absf(p.x-3)<0.5 and p.y<1.5:
		stage=2
	if stage==2 and health[root_id]<0:
		stage=3
		finish=frames
		print("DRILL CLEAR ",finish)
	if smoke and stage==3 and frames>finish+170:
		if health[root_id+1]>=0 or health[0]<=0 or pieces[target].collision_layer!=0 or debris.any(func(b):return is_instance_valid(b)):
			get_tree().quit(6)
		else:
			print("PASS breach traversal, partial collapse, cleanup")
			get_tree().quit(0)
	camera.position=p+Vector3.UP*0.65
	camera.rotation=Vector3(angle.y,angle.x,0)
	var aim=Input.is_mouse_button_pressed(MOUSE_BUTTON_RIGHT)
	camera.fov=lerpf(camera.fov,51 if aim else 76,0.2)
	weapon.position=Vector3(0.025 if aim else 0.245,-0.185 if aim else -0.24,-0.54+a.delay*0.008)
	weapon.rotation.x=0.009*a.delay-0.68*sin(a.reload*PI/90)
	center.text="x" if a.marker>0 else "+"
	center.modulate=MINT if a.marker>0 else Color.WHITE
	var prompts=["01    Shoot the mint diamond","02    Move through the opening","03    Break the orange pillar","CLEAR    /    F5 to restart"]
	info.text=("SOLSTICE    /    DUEL    /    %d kills"%a.kills) if online else "%s     %05.2f s"%[prompts[stage],(finish if finish else frames)/60.0]
	stats.text="HP   %03d       /       %s       /       ESC   Menu"%[a.hp,"RELOADING" if a.reload else "RIFLE   %02d / 24"%a.mag]


func _process(_delta):
	if "--preview" in args and not server:
		if menu and Engine.get_process_frames()>6:
			get_viewport().get_texture().get_image().save_png("user://menu.png")
			play(0)
		elif frames>10:
			get_viewport().get_texture().get_image().save_png("user://range.png")
			get_tree().quit()

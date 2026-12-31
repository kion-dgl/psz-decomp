extends SceneTree
## Run headlessly with --path pointing to the user's local Godot port.
## Only brief geometry records are written to the requested output directory.

func _init() -> void:
	var args := OS.get_cmdline_user_args()
	var dest := args[0]
	var n := int(args[1])
	var start := int(args[2]) if args.size() > 2 else 0
	var fixtures = JSON.parse_string(FileAccess.get_file_as_string("res://data/fixtures/field_seed_fixtures.json"))
	var matched := 0
	for f in fixtures["fixtures"]:
		var rng := PSZRetailPRNG.new(0, 0)
		rng.set_state_hex(f.generation_start_state_hex)
		var raw := PSZFieldGenerator.generate_retail_half_raw(int(f.seed_u32), int(f.area_num), int(f.half_mode), f.settings, rng)
		var ok: bool = raw.records.size() == f.rooms.size()
		if ok:
			for i in range(raw.records.size()):
				var r: Dictionary = raw.records[i]
				var ref: Dictionary = f.rooms[i]
				if r.room_id != ref.code or int(r.rot) != int(ref.rot):
					ok = false
				for d in range(4):
					if int(r.links[d]) != int(ref.links[d]):
						ok = false
		if ok:
			matched += 1
		else:
			print("Replay mismatch: ", f.id)
	print("Captured layouts reproduced: ", matched, "/", fixtures.fixtures.size())
	var out := FileAccess.open(dest.path_join("fields.jsonl"), FileAccess.WRITE)
	for area in range(1,8):
		for half in [0,2]:
			var stage := "%02d%s" % [area, "a" if half==0 else "b"]
			for multi in [false,true]:
				var settings := PSZFieldGenerator.get_free_field_settings("%02d" % area, multi)
				for i in range(start, start+n):
					# Independent starts, including B. No claims about A->B PRNG consumption.
					var seed_val := (i*40503 + 1337) & 65535
					var raw := PSZFieldGenerator.generate_retail_half_raw(seed_val,area,half,settings)
					var rooms := []
					for r in raw.records:
						rooms.append([r.room_id,r.rot,r.links,r.spec])
					out.store_line(JSON.stringify([stage,multi,seed_val,rooms]))
			print("Sampled ", stage)
	out.close()
	quit()

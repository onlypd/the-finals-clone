"""Build a meter-scale reference kit, separate from the procedural Win32 renderer."""
import bpy
from mathutils import Vector
from pathlib import Path
out = Path(__file__).resolve().parent / "Art"
out.mkdir(exist_ok=True)
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.context.scene.unit_settings.system = 'METRIC'
for index, (name, dims, color) in enumerate([
    ("Panel", (1.18, .28, 3), (.78,.81,.73,1)),
    ("Column", (.84,.84,3), (1,.19,.04,1)),
    ("Deck", (6,6,.3), (.04,.07,.12,1))
]):
    bpy.ops.mesh.primitive_cube_add(size=1, location=(index*5,0,dims[2]/2))
    obj=bpy.context.object
    obj.name="SM_"+name
    obj.dimensions=dims
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    bpy.context.scene.cursor.location=(index*5,0,0)
    bpy.ops.object.origin_set(type='ORIGIN_CURSOR')
    mat=bpy.data.materials.new(name)
    mat.diffuse_color=color
    mat.use_nodes=True
    mat.node_tree.nodes.get("Principled BSDF").inputs["Base Color"].default_value=color
    obj.data.materials.append(mat)
    assert obj.data.uv_layers and not obj.data.validate()
    assert all(p.normal.dot(p.center-Vector((0,0,dims[2]/2)))>0 for p in obj.data.polygons)
    hull=obj.copy()
    hull.data=obj.data.copy()
    hull.name="UCX_"+obj.name+"_00"
    bpy.context.collection.objects.link(hull)
    hull.display_type='WIRE'
    hull.hide_render=True
    bevel=obj.modifiers.new('Edge highlight','BEVEL')
    bevel.width=.018
    bevel.segments=2
bpy.ops.wm.save_as_mainfile(filepath=str(out/"BreachKit.blend"))
bpy.ops.export_scene.fbx(filepath=str(out/"BreachKit.fbx"),add_leaf_bones=False)

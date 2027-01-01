"""Blender 5.3: build the original Solstice arena kit and runtime glTF files."""
import bpy
from pathlib import Path
root=Path(__file__).resolve().parent
out=root/'game'/'models'
out.mkdir(parents=True,exist_ok=True)
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.context.preferences.filepaths.save_version=0
mats={}
for key,rgb in dict(midnight='15243A',carbon='293750',chalk='F4EEE1',mint='27FAD1',safety='FF6227',glass='126888',rubber='0B1421').items():
    mat=bpy.data.materials.new(key)
    mat.use_nodes=True
    color=tuple((x/255)**2.2 for x in bytes.fromhex(rgb))+(1,)
    mat.diffuse_color=color
    node=mat.node_tree.nodes.get('Principled BSDF')
    node.inputs['Base Color'].default_value=color
    node.inputs['Roughness'].default_value=.35
    if key=='mint':
        node.inputs['Emission Color'].default_value=color
        node.inputs['Emission Strength'].default_value=1.2
    mats[key]=mat
def start(name):
    global parent
    parent=bpy.data.objects.new(name,None)
    bpy.context.collection.objects.link(parent)
def part(pos,size,key,edge=.012,angle=0):
    bpy.ops.mesh.primitive_cube_add(size=1,location=pos)
    obj=bpy.context.object
    obj.dimensions=size
    bpy.ops.object.transform_apply(location=False,rotation=True,scale=True)
    obj.parent=parent
    obj.name=parent.name+'_'+key
    obj.rotation_euler.y=angle
    obj.data.materials.append(mats[key])
    assert obj.data.uv_layers and not obj.data.validate()
    bevel=obj.modifiers.new('Chamfer','BEVEL')
    bevel.width=min(edge,min(size)*.2)
    bevel.segments=2
def save(x):
    bpy.ops.object.select_all(action='DESELECT')
    for o in [parent,*parent.children]: o.select_set(True)
    bpy.ops.export_scene.gltf(filepath=str(out/(parent.name+'.glb')),use_selection=True,export_format='GLB',export_apply=True)
    parent.location.x=x
start('Panel')
part((0,0,0),(1.19,.26,3),'chalk',.035)
for s in [-1,1]:
    part((0,s*.132,.87),(1.18,.012,.18),'midnight')
    for i in range(3):part((-.4+i*.13,s*.142,.87),(.065,.012,.13),'safety',.003,-.28)
    part((0,s*.132,-1.33),(1.16,.012,.11),'carbon')
save(-4)
start('Pillar')
part((0,0,0),(.76,.76,3),'safety',.075)
for s in [-1,1]:
    part((0,0,s*1.28),(.84,.84,.34),'carbon',.04)
    part((0,0,s*1.08),(.8,.8,.06),'mint')
    for i in range(4):part((0,.38*s,-.36+i*.22),(.5,.035,.08),'midnight',.008,-.28)
save(-2)
start('Rifle')
for pos,size,key in [
 ((0,.04,0),(.135,.48,.14),'chalk'),((0,.31,0),(.11,.22,.11),'carbon'),
 ((0,.46,0),(.075,.19,.075),'rubber'),((0,.55,0),(.085,.08,.085),'safety'),
 ((0,0,.082),(.08,.41,.038),'midnight'),((0,-.09,.13),(.084,.08,.071),'carbon'),
 ((0,-.134,.134),(.055,.008,.028),'mint'),((0,.06,-.13),(.09,.115,.18),'rubber'),
 ((0,-.25,0),(.12,.18,.12),'midnight'),((0,-.344,.012),(.077,.01,.023),'mint')]:
    part(pos,size,key)
for s in [-1,1]:
    for i in range(5):part((.068*s,.05+i*.038,0),(.01,.02,.067),'midnight')
    part((.07*s,-.08,0),(.012,.11,.1),'safety')
save(0)
start('Runner')
part((0,0,1.14),(.49,.34,.65),'safety',.08)
part((0,0,1.65),(.38,.37,.37),'chalk',.07)
part((0,.185,1.67),(.36,.055,.124),'glass')
for s in [-1,1]:
    part((s*.144,0,.46),(.205,.26,.89),'carbon',.05)
    part((s*.316,0,1.1),(.134,.25,.6),'midnight')
    part((s*.144,.05,.1),(.22,.37,.19),'rubber')
save(2)
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Art'/'Solstice.blend'))

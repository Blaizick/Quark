using System.IO.Pipes;
using System.Reflection;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using System.Runtime.InteropServices.Marshalling;
using System.Text;
using Microsoft.VisualBasic;
using Microsoft.VisualBasic.FileIO;
using Quark.Interop;

namespace Quark.Interop
{
    [StructLayout(LayoutKind.Sequential)]
    public unsafe struct UnmanagedCallbacks
    {
        public delegate* unmanaged<IntPtr, void> Log_Info;
        public delegate* unmanaged<IntPtr, void> Log_Warning;
        public delegate* unmanaged<IntPtr, void> Log_Error;
        
        public delegate* unmanaged<IntPtr> String_Create;
        public delegate* unmanaged<IntPtr, int, void> String_Realloc;
        public delegate* unmanaged<IntPtr, void> String_Delete;
        
        public delegate* unmanaged<int, IntPtr> Allocate;
        public delegate* unmanaged<IntPtr, void> Free;
        
        public delegate* unmanaged<IntPtr> GameObject_Create;
        public delegate* unmanaged<uint, void> GameObject_Destroy;
        public delegate* unmanaged<uint, IntPtr> GameObject_Get;

        public delegate* unmanaged<uint, Vector2, void> Transform_SetPosition;
        public delegate* unmanaged<uint, Vector2, void> Transform_SetSize;
        public delegate* unmanaged<uint, float, void> Transform_SetRotation;
        public delegate* unmanaged<uint, Vector2> Transform_GetPosition;
        public delegate* unmanaged<uint, Vector2> Transform_GetSize;
        public delegate* unmanaged<uint, float> Transform_GetRotation;

        public delegate* unmanaged<uint, uint, IntPtr> Component_Add;
        public delegate* unmanaged<uint, uint, void> Component_Remove;
        public delegate* unmanaged<uint, uint, IntPtr> Component_Get;
        public delegate* unmanaged<uint, uint, bool> Component_Has;

        public delegate* unmanaged<IntPtr, uint> Texture_Load;

        public delegate* unmanaged<uint, uint> Sprite_CreateFromTexture;
        public delegate* unmanaged<uint, uint, void> Sprite_SetTexture;
        public delegate* unmanaged<uint, uint> Sprite_GetTexture;

        public delegate* unmanaged<uint, uint, void> SpriteRendererComponent_SetSprite;
        public delegate* unmanaged<uint, Color, void> SpriteRendererComponent_SetColor;
        public delegate* unmanaged<uint, uint> SpriteRendererComponent_GetSprite;
        public delegate* unmanaged<uint, Color> SpriteRendererComponent_GetColor;

        public delegate* unmanaged<uint, IntPtr, void> NameComponent_SetName;
        public delegate* unmanaged<uint, IntPtr> NameComponent_GetName;

        public delegate* unmanaged<NativeArray.Layout, IntPtr> Array_Create;
        public delegate* unmanaged<IntPtr, void> Array_Delete;
    }

    [StructLayout(LayoutKind.Sequential)]
    public unsafe struct ManagedCallbacks
    {
        public delegate* unmanaged<void> QuarkSandbox_Init;
        public delegate* unmanaged<void> QuarkSandbox_Update;
        public delegate* unmanaged<void> QuarkSandbox_Exit;

        public delegate* unmanaged<IntPtr> Reflection_GetAllMonoBehaviourTypes;
        // public delegate* unmanaged<uint, IntPtr> Reflection_GetAllFieldTypeFields;
        public delegate* unmanaged<uint, IntPtr> Reflection_GetTypeName;
        public delegate* unmanaged<uint, IntPtr> Reflection_GetTypeFields;
        
        public delegate* unmanaged<MonoField, IntPtr> Field_GetName;
        public delegate* unmanaged<MonoField, uint> Field_GetType;
        public delegate* unmanaged<IntPtr, MonoField, int, void> Field_SetInt32Value;
        public delegate* unmanaged<IntPtr, MonoField, int> Field_GetInt32Value;
        public delegate* unmanaged<IntPtr, MonoField, uint, void> Field_SetUint32Value;
        public delegate* unmanaged<IntPtr, MonoField, uint> Field_GetUint32Value;
        public delegate* unmanaged<IntPtr, MonoField, float, void> Field_SetFloatValue;
        public delegate* unmanaged<IntPtr, MonoField, float> Field_GetFloatValue;
        public delegate* unmanaged<IntPtr, MonoField, NativeBool, void> Field_SetBooleanValue;
        public delegate* unmanaged<IntPtr, MonoField, NativeBool> Field_GetBooleanValue;
        public delegate* unmanaged<IntPtr, MonoField, IntPtr, void> Field_SetStringValue;
        public delegate* unmanaged<IntPtr, MonoField, IntPtr> Field_GetStringValue;

        public delegate* unmanaged<uint, IntPtr> Core_CreateObjectById;
        public delegate* unmanaged<IntPtr, void> Core_FreeObject;

        public delegate* unmanaged<IntPtr, void> MonoBehaviour_CallStart;
        public delegate* unmanaged<IntPtr, void> MonoBehaviour_CallUpdate;
        public delegate* unmanaged<IntPtr, void> MonoBehaviour_CallOnDestroy;

        public delegate* unmanaged<uint, IntPtr> GameObject_CreateInstance;

        public delegate* unmanaged<uint, uint, IntPtr> Component_CreateInstance;

        public static void Set(ref ManagedCallbacks managedCallbacks)
        {
            managedCallbacks.QuarkSandbox_Init = &Quark.Interop.Sandbox.Init;
            managedCallbacks.QuarkSandbox_Update = &Quark.Interop.Sandbox.Update;
            managedCallbacks.QuarkSandbox_Exit = &Quark.Interop.Sandbox.Exit;

            managedCallbacks.Reflection_GetAllMonoBehaviourTypes = &Quark.Interop.Reflection.GetAllMonoBehaviourTypes;
            managedCallbacks.Reflection_GetTypeName = &Quark.Interop.Reflection.GetTypeName;
            managedCallbacks.Reflection_GetTypeFields = &Quark.Interop.Reflection.GetTypeFields;

            managedCallbacks.Field_GetName = &Quark.Interop.MonoField.GetName;
            managedCallbacks.Field_GetType = &Quark.Interop.MonoField._GetType;
            managedCallbacks.Field_SetInt32Value = &Quark.Interop.MonoField.SetInt32Value;
            managedCallbacks.Field_GetInt32Value = &Quark.Interop.MonoField.GetInt32Value;
            managedCallbacks.Field_SetUint32Value = &Quark.Interop.MonoField.SetUint32Value;
            managedCallbacks.Field_GetUint32Value = &Quark.Interop.MonoField.GetUint32Value;
            managedCallbacks.Field_SetFloatValue = &Quark.Interop.MonoField.SetFloatValue;
            managedCallbacks.Field_GetFloatValue = &Quark.Interop.MonoField.GetFloatValue;
            managedCallbacks.Field_SetBooleanValue = &Quark.Interop.MonoField.SetBooleanValue;
            managedCallbacks.Field_GetBooleanValue = &Quark.Interop.MonoField.GetBooleanValue;
            managedCallbacks.Field_SetStringValue = &Quark.Interop.MonoField.SetStringValue;
            managedCallbacks.Field_GetStringValue = &Quark.Interop.MonoField.GetStringValue;


            managedCallbacks.Core_CreateObjectById = &Quark.Interop.Core.CreateObjectById;
            managedCallbacks.Core_FreeObject = &Quark.Interop.Core.FreeObject;
        
            managedCallbacks.MonoBehaviour_CallStart = &MonoBehaviourInterop.CallStart;
            managedCallbacks.MonoBehaviour_CallUpdate = &MonoBehaviourInterop.CallUpdate;
            managedCallbacks.MonoBehaviour_CallOnDestroy = &MonoBehaviourInterop.CallOnDestroy;

            managedCallbacks.GameObject_CreateInstance = &Quark.Interop.GameObject.CreateInstance;
            managedCallbacks.Component_CreateInstance = &Quark.Interop.Component.CreateInstance;
        }
    }

    public static class Main
    {
        public static UnmanagedCallbacks unmanagedCallbacks;
        public static ManagedCallbacks managedCallbacks;
        public static MonoReflectionManager monoReflectionManager;

        [UnmanagedCallersOnly]
        public static unsafe void Initialize(IntPtr managedCallbacks, int* managedCallbacksSize, IntPtr unmanagedCallbacks, int unmanagedCallbacksSize)
        {
            if (unmanagedCallbacksSize != sizeof(UnmanagedCallbacks))
            {
                throw new ArgumentException($"Fxr: Unmanaged callbacks size mismatches! {unmanagedCallbacksSize}/{sizeof(UnmanagedCallbacks)}", nameof(unmanagedCallbacksSize));
            }
            Main.unmanagedCallbacks = Unsafe.AsRef<UnmanagedCallbacks>((void*)unmanagedCallbacks);

            *managedCallbacksSize = sizeof(ManagedCallbacks);
            ref var managedCallbacksRef = ref Unsafe.AsRef<ManagedCallbacks>((ManagedCallbacks*)managedCallbacks);
            ManagedCallbacks.Set(ref managedCallbacksRef);

            monoReflectionManager = new();
            monoReflectionManager.Init();

            var go = Quark.GameObject.Create();
            var tr = go.AddComponent<TestScript>();

            Log.Info("Cs Initialized");
        }
    }
}

namespace Quark 
{
    public static class Log
    {
        public static unsafe void Info(string message)
        {
            IntPtr ptr = NativeStringUtils.CreateString(message);
            Main.unmanagedCallbacks.Log_Info(ptr);
            NativeStringUtils.DeleteString(ptr);
        }
        public static unsafe void Warning(string message)
        {
            IntPtr ptr = NativeStringUtils.CreateString(message);
            Main.unmanagedCallbacks.Log_Warning(ptr);
            NativeStringUtils.DeleteString(ptr);
        }
        public static unsafe void Error(string message)
        {
            IntPtr ptr = NativeStringUtils.CreateString(message);
            Main.unmanagedCallbacks.Log_Error(ptr);
            NativeStringUtils.DeleteString(ptr);
        }
    }
}

namespace Quark
{
    public class Sandbox
    {
        public static void Init()
        {
        }

        public static void Update()
        {
            // Log.Info("Update");
        }

        public static void Exit()
        {
            // Log.Info("Exit");
        }
    }
}

namespace Quark.Interop
{
    public static class Sandbox
    {
        [UnmanagedCallersOnly]
        public static void Init()
        {
            Quark.Sandbox.Init();
        }

        [UnmanagedCallersOnly]
        public static void Update()
        {
            Quark.Sandbox.Update();
        }

        [UnmanagedCallersOnly]
        public static void Exit()
        {
            Quark.Sandbox.Exit();
        }
    }

    public static unsafe class Reflection
    {
        // [UnmanagedCallersOnly]
        // public static IntPtr GetAllMonoBehaviourTypes(int* size)
        // {
        //     Type[] types = Assembly.
        //         GetExecutingAssembly().
        //         GetTypes().
        //         Where(i => typeof(MonoBehaviour).IsAssignableFrom(i)).
        //         ToArray();
        //     *size = types.Length;
        //     if (types.Length == 0)
        //     {
        //         return IntPtr.Zero;
        //     }
        //     uint* ptr = (uint*)Main.unmanagedCallbacks.Allocate(types.Length * sizeof(uint));
        //     for (int i = 0; i < types.Length; i++)
        //     {
        //         Type type = types[i];
        //         ptr[i] = Main.monoReflectionManager.typeToIdDic[type];
        //     }
        //     return (IntPtr)ptr;
        // }
        [UnmanagedCallersOnly]
        public static IntPtr GetAllMonoBehaviourTypes()
        {
            uint[] arr = new uint[Main.monoReflectionManager.monoBehaviourRangeMax - Main.monoReflectionManager.monoBehaviourRangeMin];
            int id = 0;
            for (uint i = Main.monoReflectionManager.monoBehaviourRangeMin; i < Main.monoReflectionManager.monoBehaviourRangeMax; i++)
            {
                arr[id++] = i;
            }
            return NativeArrayUtils.NativeArrayFromStandartArray(arr);
        }
        [UnmanagedCallersOnly]
        public static IntPtr GetTypeName(uint typeId)
        {
            string name = Main.monoReflectionManager.idToTypeDic[typeId].Name;
            return NativeStringUtils.CreateString(name);
        }
        [UnmanagedCallersOnly]
        public static IntPtr GetTypeFields(uint typeId)
        {
            Type type = Main.monoReflectionManager.idToTypeDic[typeId];
            var fields = type.GetFields();
            var fieldIds = new MonoField[fields.Length];
            for (int i = 0; i < fields.Length; i++)
            {
                fieldIds[i] = new MonoField
                {
                    id = (uint)i,
                    objectTypeId = typeId,
                };
            }
            return NativeArrayUtils.NativeArrayFromStandartArray(fieldIds);
        }
    }

    public unsafe class Core
    {
        [UnmanagedCallersOnly]
        public static IntPtr CreateObjectByName(IntPtr name)
        {
            string nameStr = NativeStringUtils.GetString(name);
            Type type = Assembly.GetExecutingAssembly().GetTypes().FirstOrDefault(t => t.FullName == nameStr);
            if (type == null)
            {
                Log.Error($"Type not found: {nameStr}");
                return IntPtr.Zero;
            }
            object obj = Activator.CreateInstance(type);
            GCHandle handle = GCHandle.Alloc(obj);
            return GCHandle.ToIntPtr(handle);
        }
        [UnmanagedCallersOnly]
        public static IntPtr CreateObjectById(uint id)
        {
            Type type = Main.monoReflectionManager.idToTypeDic[id];
            object obj = Activator.CreateInstance(type);
            GCHandle handle = GCHandle.Alloc(obj);
            return GCHandle.ToIntPtr(handle);
        }

        [UnmanagedCallersOnly]
        public static void FreeObject(IntPtr obj)
        {
            GCHandle handle = GCHandle.FromIntPtr(obj);
            handle.Free();
        }
    }
    
    public class MonoReflectionManager
    {
        public Dictionary<uint, string> idToNameDic = new();
        public Dictionary<string, uint> nameToIdDic = new();
        public Dictionary<uint, Type> idToTypeDic = new();
        public Dictionary<Type, uint> typeToIdDic = new();

        public uint nativeComponentRangeMin;
        public uint nativeComponentRangeMax;

        public uint monoBehaviourRangeMin;
        public uint monoBehaviourRangeMax;

        public void Init()
        {
            uint maxId = 0;

            void RegisterType(uint typeId, string name, Type type)
            {
                idToNameDic[typeId] = name;
                nameToIdDic[name] = typeId;
                idToTypeDic[typeId] = type;
                typeToIdDic[type] = typeId;
                maxId++;
            }
            void RegisterNativeType(uint typeId, string name, Type type)
            {
                RegisterType(typeId, $"Native.{name}", type);
            }

            var assemblies = AppDomain.CurrentDomain.GetAssemblies();

            {
                nativeComponentRangeMin = maxId;

                RegisterNativeType(0, typeof(Transform).Name, typeof(Transform));
                RegisterNativeType(1, typeof(SpriteRenderer).Name, typeof(SpriteRenderer));
                RegisterNativeType(2, typeof(NameComponent).Name, typeof(NameComponent));

                nativeComponentRangeMax = maxId;
            }

            RegisterType(3, typeof(int).FullName, typeof(int));
            RegisterType(4, typeof(uint).FullName, typeof(uint));
            RegisterType(5, typeof(float).FullName, typeof(float));
            RegisterType(6, typeof(bool).FullName, typeof(bool));
            RegisterType(7, typeof(string).FullName, typeof(string));
            
            List<Type> types = new();
            foreach (var assembly in assemblies)
            {
                types.AddRange(assembly.GetTypes());
            }

            {
                monoBehaviourRangeMin = maxId;

                Type monoBehType = typeof(MonoBehaviour);
                Type[] monoBehTypes = types.
                    Where(i => i.IsAssignableTo(monoBehType)).
                    ToArray();
                for (uint i = 0; i < monoBehTypes.Length; i++)
                {
                    Type type = monoBehTypes[i];
                    if (typeToIdDic.ContainsKey(type))
                    {
                        continue;
                    }
                    RegisterType(maxId, type.FullName, type);
                }

                monoBehaviourRangeMax = maxId;
            }
            
            for (uint i = 0; i < types.Count; i++)
            {
                Type type = types[(int)i];
                if (typeToIdDic.ContainsKey(type))
                {
                    continue;
                }
                RegisterType(maxId, type.FullName, type);
            }
        }

        public bool IsNativeComponent<T>()
        {
            uint id = typeToIdDic[typeof(T)];
            return id >= nativeComponentRangeMin && id < nativeComponentRangeMax;
        }
        public bool IsMonoBehaviour<T>()
        {
            uint id = typeToIdDic[typeof(T)];
            return id >= monoBehaviourRangeMin && id < monoBehaviourRangeMax;
        }
    }
}

namespace Quark
{
    public class TestScript : MonoBehaviour
    {
        public Sprite sprite;

        public int _int;
        public uint _uint;
        public float _float;
        public bool _bool;
        public string _string;

        public override void Start()
        {
            sprite = Sprite.CreateFromTexture(Texture.Load("image.jpg"));
            var spriteRenderer = gameObject.AddComponent<SpriteRenderer>();
            spriteRenderer.Sprite = sprite;
            spriteRenderer.Color = Color.White;
            var transform = gameObject.AddComponent<Transform>();
            transform.Size = new Vector2(1.0f, 1.0f);
            var nameComponent = gameObject.AddComponent<NameComponent>();
            nameComponent.Name = "__Test GameObject";
        }

        public override void Update()
        {
            
        }

        public override void OnDestroy()
        {
            
        }
    }

    public unsafe class Sprite
    {
        public uint id;

        public Texture Texture
        {
            get
            {
                return new Texture()
                {
                    id = Main.unmanagedCallbacks.SpriteRendererComponent_GetSprite(id),
                };
            }
            set
            {
                Main.unmanagedCallbacks.SpriteRendererComponent_SetSprite(id, value.id);
            }
        }

        public static Sprite CreateFromTexture(Texture texture)
        {
            return new Sprite()
            {
                id = Main.unmanagedCallbacks.Sprite_CreateFromTexture(texture.id)
            };
        }       
    }
    public unsafe class Texture
    {
        public uint id;

        public static Texture Load(string path)
        {
            var str = NativeStringUtils.CreateString(path);
            var texture = new Texture()
            {
                id = Main.unmanagedCallbacks.Texture_Load(str)
            };
            return texture;
        }
    }
}
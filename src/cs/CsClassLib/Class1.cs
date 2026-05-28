using System.IO.Pipes;
using System.Reflection;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using System.Runtime.InteropServices.Marshalling;
using System.Text;
using Microsoft.VisualBasic;
using Quark.Interop;

namespace Quark
{
    public unsafe class GameObject
    {
        private uint m_Id;

        public uint Id
        {
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            get
            {
                return m_Id;
            }
        }

        public GameObject()
        {
            m_Id = Main.unmanagedCallbacks.GameObject_Create();
        }

        public void Destroy()
        {
            Main.unmanagedCallbacks.GameObject_Destroy(m_Id);
        }

        public T AddComponent<T>() where T : Component
        {
            Log.Info(typeof(T).Name);
            Log.Info("---0---");
            if (Main.monoReflectionManager.IsNativeComponent<T>())
            {
                Log.Info("1");
                Main.unmanagedCallbacks.NativeComponent_Add(m_Id, Main.monoReflectionManager.typeToIdDic[typeof(T)]);
                Log.Info("2");
                var obj = Activator.CreateInstance<T>();
                Log.Info("3");
                obj.gameObject = this;
                Log.Info("4");
                return obj;
            }
            else
            {
                var gcHandlePtr = Main.unmanagedCallbacks.MonoBehaviour_Create(m_Id, Main.monoReflectionManager.typeToIdDic[typeof(T)]);
                var gcHandle = GCHandle.FromIntPtr(gcHandlePtr);
                MonoBehaviour obj = (MonoBehaviour)gcHandle.Target;
                obj.gameObject = this;
                return obj as T;
            }
        }

        public void RemoveComponent<T>() where T : Component
        {
            if (Main.monoReflectionManager.IsNativeComponent<T>())
            {
                Main.unmanagedCallbacks.NativeComponent_Remove(m_Id, Main.monoReflectionManager.typeToIdDic[typeof(T)]);
            }
            else
            {
                Main.unmanagedCallbacks.MonoBehaviour_Remove(m_Id, Main.monoReflectionManager.typeToIdDic[typeof(T)]);
            }
        }

        public T GetComponent<T>() where T : Component
        {
            if (Main.monoReflectionManager.IsNativeComponent<T>())
            {
                var obj = Activator.CreateInstance<T>();
                obj.gameObject = this;
                return obj;
            }
            else
            {
                var gcHandlePtr = Main.unmanagedCallbacks.MonoBehaviour_Get(m_Id, Main.monoReflectionManager.typeToIdDic[typeof(T)]);
                var gcHandle = GCHandle.FromIntPtr(gcHandlePtr);
                MonoBehaviour obj = (MonoBehaviour)gcHandle.Target;
                obj.gameObject = this;
                return obj as T;
            }
        }

        public bool HasComponent<T>() where T : Component
        {
            if (Main.monoReflectionManager.IsNativeComponent<T>())
            {
                return Main.unmanagedCallbacks.NativeComponent_Has(m_Id, Main.monoReflectionManager.typeToIdDic[typeof(T)]);
            }
            else
            {
                return Main.unmanagedCallbacks.MonoBehaviour_Has(m_Id, Main.monoReflectionManager.typeToIdDic[typeof(T)]);
            }
        }
    }
    public class Component
    {
        public GameObject gameObject;
    }
    public unsafe class Transform : Component
    {
        public Vector2 Position
        {
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            get
            {
                return Main.unmanagedCallbacks.Transform_GetPosition(gameObject.Id);
            }
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            set
            {
                Main.unmanagedCallbacks.Transform_SetPosition(gameObject.Id, value);
            }
        }
        public Vector2 Size
        {
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            get
            {
                return Main.unmanagedCallbacks.Transform_GetSize(gameObject.Id);
            }
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            set
            {
                Main.unmanagedCallbacks.Transform_SetSize(gameObject.Id, value);
            }
        }
        public float Rotation
        {
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            get
            {
                return Main.unmanagedCallbacks.Transform_GetRotation(gameObject.Id);
            }
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            set
            {
                Main.unmanagedCallbacks.Transform_SetRotation(gameObject.Id, value);
            }
        }
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct Vector2
    {
        private float m_X;
        private float m_Y;

        public float X
        {
            get
            {
                return m_X;
            }
            set
            {
                m_X = value;
            }
        }
        public float Y
        {
            get
            {
                return m_Y;
            }
            set
            {
                m_Y = value;
            }
        }

        public Vector2(float x, float y)
        {
            m_X = x;
            m_Y = y;
        }
        public Vector2(float scalar)
        {
            m_X = scalar;
            m_Y = scalar;
        }
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct Color
    {
        private byte m_R;
        private byte m_G;
        private byte m_B;
        private byte m_A;

        public byte R
        {
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            get
            {
                return m_R;
            }
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            set
            {
                m_R = value;
            }
        }
        public byte G
        {
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            get
            {
                return m_G;
            }
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            set
            {
                m_G = value;
            }
        }
        public byte B
        {
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            get
            {
                return m_B;
            }
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            set
            {
                m_B = value;
            }
        }
        public byte A
        {
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            get
            {
                return m_A;
            }
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            set
            {
                m_A = value;
            }
        }
        
        public float Rf
        {
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            get
            {
                return m_R / 255.0f;
            }
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            set
            {
                m_R = (byte)(value * 255.0f);
            }
        }
        public float Gf
        {
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            get
            {
                return m_G / 255.0f;
            }
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            set
            {
                m_G = (byte)(value * 255.0f);
            }
        }
        public float Bf
        {
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            get
            {
                return m_B / 255.0f;
            }
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            set
            {
                m_B = (byte)(value * 255.0f);
            }
        }
        public float Af
        {
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            get
            {
                return m_A / 255.0f;
            }
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            set
            {
                m_A = (byte)(value * 255.0f);
            }
        }

        public Color(byte r, byte g, byte  b, byte a)
        {
            R = r;
            G = g;
            B = b;
            A = a;            
        }
        public Color(float r, float g, float b, float a)
        {
            Rf = r;
            Gf = g;
            Bf = b;
            Af = a;
        }
    
        public static Color White => new Color(1.0f, 1.0f, 1.0f, 1.0f);
    }
}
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
        
        public delegate* unmanaged<TestStruct> PushTestStruct;
        
        public delegate* unmanaged<uint> GameObject_Create;
        public delegate* unmanaged<uint, void> GameObject_Destroy;

        public delegate* unmanaged<uint, Vector2, void> Transform_SetPosition;
        public delegate* unmanaged<uint, Vector2, void> Transform_SetSize;
        public delegate* unmanaged<uint, float, void> Transform_SetRotation;
        public delegate* unmanaged<uint, Vector2> Transform_GetPosition;
        public delegate* unmanaged<uint, Vector2> Transform_GetSize;
        public delegate* unmanaged<uint, float> Transform_GetRotation;

        public delegate* unmanaged<uint, uint, IntPtr> MonoBehaviour_Create;
        public delegate* unmanaged<uint, uint, void> MonoBehaviour_Remove;
        public delegate* unmanaged<uint, uint, IntPtr> MonoBehaviour_Get;
        public delegate* unmanaged<uint, uint, bool> MonoBehaviour_Has;

        public delegate* unmanaged<uint, uint, void> NativeComponent_Add;
        public delegate* unmanaged<uint, uint, void> NativeComponent_Remove;
        public delegate* unmanaged<uint, uint, bool> NativeComponent_Has;
    
        public delegate* unmanaged<IntPtr, uint> Texture_Load;

        public delegate* unmanaged<uint, uint> Sprite_CreateFromTexture;
        public delegate* unmanaged<uint, uint, void> Sprite_SetTexture;
        public delegate* unmanaged<uint, uint> Sprite_GetTexture;

        public delegate* unmanaged<uint, uint, void> SpriteRendererComponent_SetSprite;
        public delegate* unmanaged<uint, Color, void> SpriteRendererComponent_SetColor;
        public delegate* unmanaged<uint, uint> SpriteRendererComponent_GetSprite;
        public delegate* unmanaged<uint, Color> SpriteRendererComponent_GetColor;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct TestStruct
    {
        public uint a;
    }

    [StructLayout(LayoutKind.Sequential)]
    public unsafe struct NativeString
    {
        public IntPtr data;
        public int length;
    }

    public unsafe struct NativeStringUtils
    {
        public static IntPtr CreateString(string text)
        {
            if (text.Length <= 0)
            {
                return IntPtr.Zero;
            }
            byte[] bytes = Encoding.UTF8.GetBytes(text);
            var ptr = Main.unmanagedCallbacks.String_Create();
            Main.unmanagedCallbacks.String_Realloc(ptr, bytes.Length);
            Marshal.Copy(bytes, 0, ((NativeString*)ptr)->data, bytes.Length);
            return ptr;
        }
        public static void DeleteString(IntPtr nativeString)
        {
            Main.unmanagedCallbacks.String_Delete(nativeString);
        }

        public static string GetString(IntPtr nativeString)
        {
            if (nativeString == IntPtr.Zero)
            {
                return string.Empty;
            }
            var str = (NativeString*)nativeString;
            if (str->length <= 0)
            {
                return string.Empty;
            }
            byte[] bytes = new byte[str->length];
            Marshal.Copy(str->data, bytes, 0, bytes.Length);
            return Encoding.UTF8.GetString(bytes);
        }
    }

    [StructLayout(LayoutKind.Sequential)]
    public unsafe struct ManagedCallbacks
    {
        public delegate* unmanaged<void> QuarkSandbox_Init;
        public delegate* unmanaged<void> QuarkSandbox_Update;
        public delegate* unmanaged<void> QuarkSandbox_Exit;

        // public delegate* unmanaged<int*, IntPtr> Reflection_GetAllTypesInAssembly;
        // public delegate* unmanaged<IntPtr, int*, IntPtr> Reflection_GetAllTypesDeriveOf;
        public delegate* unmanaged<int*, IntPtr> Reflection_GetAllMonoBehaviourTypes;
        public delegate* unmanaged<uint, IntPtr> Reflection_GetTypeName;

        public delegate* unmanaged<TestStruct> GetTestStruct;

        public delegate* unmanaged<uint, IntPtr> Core_CreateObjectById;
        public delegate* unmanaged<IntPtr, void> Core_FreeObject;

        public delegate* unmanaged<IntPtr, void> MonoBehaviour_CallStart;
        public delegate* unmanaged<IntPtr, void> MonoBehaviour_CallUpdate;
        public delegate* unmanaged<IntPtr, void> MonoBehaviour_CallOnDestroy;

        public static void Set(ref ManagedCallbacks managedCallbacks)
        {
            managedCallbacks.QuarkSandbox_Init = &Quark.Interop.Sandbox.Init;
            managedCallbacks.QuarkSandbox_Update = &Quark.Interop.Sandbox.Update;
            managedCallbacks.QuarkSandbox_Exit = &Quark.Interop.Sandbox.Exit;

            managedCallbacks.Reflection_GetAllMonoBehaviourTypes = &Quark.Interop.Reflection.GetAllMonoBehaviourTypes;
            managedCallbacks.Reflection_GetTypeName = &Quark.Interop.Reflection.GetTypeName;
            // managedCallbacks.Reflection_GetAllTypesInAssembly = &Quark.Interop.Reflection.GetAllTypesInAssembly;
            // managedCallbacks.Reflection_GetAllTypesDeriveOf = &Quark.Interop.Reflection.GetAllTypesDeriveOf;
            
            managedCallbacks.GetTestStruct = &_GetTestStruct;

            managedCallbacks.Core_CreateObjectById = &Quark.Interop.Core.CreateObjectById;
            managedCallbacks.Core_FreeObject = &Quark.Interop.Core.FreeObject;
        
            managedCallbacks.MonoBehaviour_CallStart = &MonoBehaviourInterop.CallStart;
            managedCallbacks.MonoBehaviour_CallUpdate = &MonoBehaviourInterop.CallUpdate;
            managedCallbacks.MonoBehaviour_CallOnDestroy = &MonoBehaviourInterop.CallOnDestroy;
        }

        [UnmanagedCallersOnly]
        public static TestStruct _GetTestStruct() => new TestStruct(){a = 312};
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

            Log.Info("Cs Initialized");

            Log.Info($"C#: {Main.unmanagedCallbacks.PushTestStruct().a}");
        
            monoReflectionManager = new();
            monoReflectionManager.Init();

            var go = new Quark.GameObject();
            var tr = go.AddComponent<TestScript>();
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

    [StructLayout(LayoutKind.Sequential)]
    public unsafe struct NativeArray
    {
        public IntPtr data;
        public int size;
    }

    public static unsafe class Reflection
    {
        // [UnmanagedCallersOnly]
        // public static IntPtr GetAllTypesInAssembly(int* size)
        // {
        //     string[] strings = Assembly.
        //         GetExecutingAssembly().
        //         GetTypes().
        //         Select(i => i.FullName).
        //         ToArray();
        //     if (strings.Length == 0)
        //     {
        //         *size = 0;
        //         return IntPtr.Zero;
        //     }
        //     IntPtr stringsPtr = Main.unmanagedCallbacks.Allocate(sizeof(IntPtr) * strings.Length);
        //     for (int i = 0; i < strings.Length; i++)
        //     {
        //         var strPtr = NativeStringUtils.CreateString(strings[i]);
        //         ((IntPtr*)stringsPtr)[i] = strPtr;
        //     }
        //     *size = strings.Length;
        //     return stringsPtr;
        // }
        // [UnmanagedCallersOnly]
        // public static IntPtr GetAllTypesDeriveOf(IntPtr baseTypeName, int* size)
        // {
        //     Type type = Assembly.
        //         GetExecutingAssembly().
        //         GetTypes().
        //         FirstOrDefault(t => t.FullName == NativeStringUtils.GetString(baseTypeName));
        //     if (type == null)
        //     {
        //         Log.Error($"Base type not found: {NativeStringUtils.GetString(baseTypeName)}");
        //         return IntPtr.Zero;
        //     }
        //     string[] strings = Assembly.
        //         GetExecutingAssembly().
        //         GetTypes().
        //         Where(t => t.IsSubclassOf(type)).
        //         Select(i => i.FullName).
        //         ToArray();
        //     if (strings.Length == 0)
        //     {
        //         *size = 0;
        //         return IntPtr.Zero;
        //     }
        //     IntPtr stringsPtr = Main.unmanagedCallbacks.Allocate(sizeof(IntPtr) * strings.Length);
        //     for (int i = 0; i < strings.Length; i++)
        //     {
        //         var strPtr = NativeStringUtils.CreateString(strings[i]);
        //         ((IntPtr*)stringsPtr)[i] = strPtr;
        //         Log.Info($"Found type: {strings[i]}");
        //     }
        //     *size = strings.Length;
        //     return stringsPtr;
        // }
        [UnmanagedCallersOnly]
        public static IntPtr GetAllMonoBehaviourTypes(int* size)
        {
            Type[] types = Assembly.
                GetExecutingAssembly().
                GetTypes().
                Where(i => typeof(MonoBehaviour).IsAssignableFrom(i)).
                ToArray();
            *size = types.Length;
            if (types.Length == 0)
            {
                return IntPtr.Zero;
            }
            uint* ptr = (uint*)Main.unmanagedCallbacks.Allocate(types.Length * sizeof(uint));
            for (int i = 0; i < types.Length; i++)
            {
                Type type = types[i];
                ptr[i] = Main.monoReflectionManager.typeToIdDic[type];
            }
            return (IntPtr)ptr;
        }
        [UnmanagedCallersOnly]
        public static IntPtr GetTypeName(uint typeId)
        {
            string name = Main.monoReflectionManager.idToTypeDic[typeId].Name;
            return NativeStringUtils.CreateString(name);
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

        public uint nativeTypeThreashold;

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

            RegisterNativeType(0, typeof(Transform).Name, typeof(Transform));
            RegisterNativeType(1, typeof(SpriteRenderer).Name, typeof(SpriteRenderer));
            
            nativeTypeThreashold = maxId;

            Type monoBehType = typeof(MonoBehaviour);
            Type[] monoBehTypes = Assembly.
                GetExecutingAssembly().
                GetTypes().
                Where(i => monoBehType.IsAssignableFrom(i)).
                ToArray();
            for (uint i = 0; i < monoBehTypes.Length; i++)
            {
                Type type = monoBehTypes[i];
                RegisterType(maxId, type.FullName, type);
            }
        }

        public bool IsNativeComponent<T>()
        {
            return typeToIdDic[typeof(T)] < nativeTypeThreashold;
        }
    }

    public class MonoBehaviourInterop
    {
        [UnmanagedCallersOnly]
        public static void CallStart(IntPtr gcHandlePtr)
        {
            var gcHandle = GCHandle.FromIntPtr(gcHandlePtr);
            ((MonoBehaviour)gcHandle.Target).Start();
        }
        [UnmanagedCallersOnly]
        public static void CallUpdate(IntPtr gcHandlePtr)
        {
            var gcHandle = GCHandle.FromIntPtr(gcHandlePtr);
            ((MonoBehaviour)gcHandle.Target).Update();
        }
        [UnmanagedCallersOnly]
        public static void CallOnDestroy(IntPtr gcHandlePtr)
        {
            var gcHandle = GCHandle.FromIntPtr(gcHandlePtr);
            ((MonoBehaviour)gcHandle.Target).OnDestroy();
        }
    }
}

namespace Quark
{
    public class MonoBehaviour : Component
    {
        public virtual void Start()
        {
            
        }

        public virtual void Update()
        {
            
        }

        public virtual void OnDestroy()
        {
            
        }
    }

    public class TestScript : MonoBehaviour
    {
        public int value = 123;
        public Sprite sprite;

        public override void Start()
        {
            sprite = Sprite.CreateFromTexture(Texture.Load("image.jpg"));
            Log.Info((sprite == null).ToString());
            var spriteRenderer = gameObject.AddComponent<SpriteRenderer>();
            Log.Info((spriteRenderer == null).ToString());
            spriteRenderer.Sprite = sprite;
            spriteRenderer.Color = Color.White;
            var transform = gameObject.AddComponent<Transform>();
            Log.Info((transform == null).ToString());
            transform.Size = new Vector2(1.0f, 1.0f);

            // Log.Info("TestScript Start");
        }

        public override void Update()
        {
            // Log.Info("TestScript Update");
        }

        public override void OnDestroy()
        {
            // Log.Info("TestScript OnDestroy");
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

    public unsafe class SpriteRenderer : Component
    {
        public Sprite Sprite
        {
            get
            {
                return new Sprite()
                {
                    id = Main.unmanagedCallbacks.SpriteRendererComponent_GetSprite(gameObject.Id)
                };
            }
            set
            {
                Main.unmanagedCallbacks.SpriteRendererComponent_SetSprite(gameObject.Id, value.id);
            }
        }
        public Color Color
        {
            get
            {
                return Main.unmanagedCallbacks.SpriteRendererComponent_GetColor(gameObject.Id);
            }
            set
            {
                Main.unmanagedCallbacks.SpriteRendererComponent_SetColor(gameObject.Id, value);
            }
        }
    }
}
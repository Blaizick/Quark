using System.IO.Pipes;
using System.Reflection;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using System.Runtime.InteropServices.Marshalling;
using System.Text;
using Microsoft.VisualBasic;
using Quark.Interop;

namespace Quark.Interop
{
    public unsafe class GameObject
    {
        [UnmanagedCallersOnly]
        public static IntPtr CreateInstance(uint id)
        {
            var obj = new Quark.GameObject(id);
            var handle = GCHandle.Alloc(obj);
            return GCHandle.ToIntPtr(handle);
        }
    }

    public unsafe class Component
    {
        [UnmanagedCallersOnly]
        public static IntPtr CreateInstance(uint gameObjectId, uint id)
        {
            var type = Main.monoReflectionManager.idToTypeDic[id];
            var obj = (Quark.Component)Activator.CreateInstance(type);
            obj.gameObject = Quark.GameObject.Get(gameObjectId);
            var handle = GCHandle.Alloc(obj);
            return GCHandle.ToIntPtr(handle);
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
    public unsafe class GameObject
    {
        private uint m_Id;

        public GameObject() {}
        public GameObject(uint id)
        {
            m_Id = id;
        }

        public uint Id
        {
            [MethodImpl(MethodImplOptions.AggressiveInlining)]
            get
            {
                return m_Id;
            }
        }

        public static Quark.GameObject Create()
        {
            var gcHandlePtr = Main.unmanagedCallbacks.GameObject_Create();
            var gcHandle = GCHandle.FromIntPtr(gcHandlePtr);
            return (Quark.GameObject)gcHandle.Target;
        }

        public void Destroy()
        {
            Main.unmanagedCallbacks.GameObject_Destroy(m_Id);
        }

        public T AddComponent<T>() where T : Component
        {
            // T obj;
            // IntPtr gcHandlePtr;

            IntPtr gcHandlePtr = Main.unmanagedCallbacks.Component_Add(m_Id, Main.monoReflectionManager.typeToIdDic[typeof(T)]);
            return (T)GCHandle.FromIntPtr(gcHandlePtr).Target;
            
            // var componentTypeId = Main.monoReflectionManager.typeToIdDic[typeof(T)];
            // if (Main.monoReflectionManager.IsNativeComponent<T>())
            // {
                // obj = Activator.CreateInstance<T>();
                // gcHandlePtr = GCHandle.ToIntPtr(GCHandle.Alloc(obj));
                // Main.unmanagedCallbacks.NativeComponent_Add(m_Id, componentTypeId);
            // }
            // else
            // {
                // gcHandlePtr = Main.unmanagedCallbacks.MonoBehaviour_Create(m_Id, componentTypeId);
                // obj = (T)GCHandle.FromIntPtr(gcHandlePtr).Target;
            // }
            // 
            // obj.gameObject = this;
// 
            // if (obj is MonoBehaviour monoBehaviour)
            // {
                // monoBehaviour.Start();
            // }
// 
            // Main.unmanagedCallbacks.Component_Register(m_Id, componentTypeId, gcHandlePtr);
// 
            // return obj;
        }

        public void RemoveComponent<T>() where T : Component
        {
            Main.unmanagedCallbacks.Component_Remove(m_Id, Main.monoReflectionManager.typeToIdDic[typeof(T)]);
            // var componentTypeId = Main.monoReflectionManager.typeToIdDic[typeof(T)];
            // if (Main.monoReflectionManager.IsNativeComponent<T>())
            // {
            //     Main.unmanagedCallbacks.NativeComponent_Remove(m_Id, componentTypeId);
            // }
            // else
            // {
            //     (GetComponent<T>() as MonoBehaviour).OnDestroy();
            //     Main.unmanagedCallbacks.MonoBehaviour_Remove(m_Id, componentTypeId);
            // }
            // Main.unmanagedCallbacks.Component_Unregister(m_Id, componentTypeId);
        }

        public T GetComponent<T>() where T : Component
        {
            var gcHandlePtr = Main.unmanagedCallbacks.Component_Get(m_Id, Main.monoReflectionManager.typeToIdDic[typeof(T)]);
            return (T)GCHandle.FromIntPtr(gcHandlePtr).Target;
            // if (Main.monoReflectionManager.IsNativeComponent<T>())
            // {
            //     var obj = Activator.CreateInstance<T>();
            //     // obj.gameObject = this;
            //     return obj;
            // }
            // else
            // {
            //     var gcHandlePtr = Main.unmanagedCallbacks.MonoBehaviour_Get(m_Id, Main.monoReflectionManager.typeToIdDic[typeof(T)]);
            //     var gcHandle = GCHandle.FromIntPtr(gcHandlePtr);
            //     MonoBehaviour obj = (MonoBehaviour)gcHandle.Target;
            //     // obj.gameObject = this;
            //     return obj as T;
            // }
        }

        public bool HasComponent<T>() where T : Component
        {
            return Main.unmanagedCallbacks.Component_Has(m_Id, Main.monoReflectionManager.typeToIdDic[typeof(T)]);
            // if (Main.monoReflectionManager.IsNativeComponent<T>())
            // {
            //     return Main.unmanagedCallbacks.NativeComponent_Has(m_Id, Main.monoReflectionManager.typeToIdDic[typeof(T)]);
            // }
            // else
            // {
            //     return Main.unmanagedCallbacks.MonoBehaviour_Has(m_Id, Main.monoReflectionManager.typeToIdDic[typeof(T)]);
            // }
        }

        public static GameObject Get(uint id)
        {
            var handle = GCHandle.FromIntPtr(Main.unmanagedCallbacks.GameObject_Get(id));
            return (GameObject)handle.Target;
        }
    }
    public unsafe class Component
    {
        public GameObject gameObject;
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
    public unsafe class NameComponent : Component
    {
        public string Name
        {
            get
            {
                var str = Main.unmanagedCallbacks.NameComponent_GetName(gameObject.Id);
                string result = NativeStringUtils.GetString(str);
                NativeStringUtils.DeleteString(str);
                return result;
            }
            set
            {
                var str = NativeStringUtils.CreateString(value);
                Main.unmanagedCallbacks.NameComponent_SetName(gameObject.Id, str);
                NativeStringUtils.DeleteString(str);
            }
        }        
    }
}
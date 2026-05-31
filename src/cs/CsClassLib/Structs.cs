using System.Diagnostics.CodeAnalysis;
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
    public unsafe struct NativeString
    {
        public IntPtr data;
        public int length;
    }

    public unsafe class NativeStringUtils
    {
        public static IntPtr CreateString(string text)
        {
            if (text == null || text.Length <= 0)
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

    public unsafe struct NativeArray
    {
        public IntPtr data;
        public struct Layout
        {
            public uint size;
        }
        public Layout layout;
    }

    public static unsafe class NativeArrayUtils
    {
        public static IntPtr NativeArrayFromStandartArray<T>(T[] arr) where T : unmanaged
        {
            if (arr.Length == 0)
            {
                return IntPtr.Zero;
            }
            NativeArray.Layout layout = new NativeArray.Layout() 
            {
                size = (uint)(arr.Length * sizeof(T)),
            };
            IntPtr nArrIntPtr = Main.unmanagedCallbacks.Array_Create(layout);
            NativeArray* nArrPtr = (NativeArray*)nArrIntPtr;
            fixed (T* src = arr)
            {
                Buffer.MemoryCopy(src, nArrPtr->data.ToPointer(), layout.size, layout.size);
            }
            return nArrIntPtr;
        }

        public static T[] GetArray<T>(IntPtr nArrIntPtr) where T : unmanaged
        {
            if (nArrIntPtr == IntPtr.Zero)
            {
                return Array.Empty<T>();
            }
            NativeArray* nArrPtr = (NativeArray*)nArrIntPtr;

            if (nArrPtr->data == IntPtr.Zero)
            {
                return Array.Empty<T>();
            }

            int count = checked((int)(nArrPtr->layout.size / sizeof(T)));
            T[] result = new T[count];
            fixed (T* dst = result)
            {
                Buffer.MemoryCopy(nArrPtr->data.ToPointer(), dst, nArrPtr->layout.size, nArrPtr->layout.size);
            }

            return result;
        }
    }

    [StructLayout(LayoutKind.Sequential)]
    public unsafe struct MonoField
    {
        public uint objectTypeId;
        public uint id;
        
        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static FieldInfo NativeFieldToFieldInfo(MonoField field)
        {
            return Main.monoReflectionManager.idToTypeDic[field.objectTypeId].GetFields()[field.id];
        }
        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static void FieldSetValue(IntPtr objGcHandlePtr, MonoField field, object value)
        {
            object obj = GCHandle.FromIntPtr(objGcHandlePtr).Target;
            FieldInfo f = NativeFieldToFieldInfo(field);
            f.SetValue(obj, value);
        }
        [MethodImpl(MethodImplOptions.AggressiveInlining)]
        public static T FieldGetValue<T>(IntPtr objGcHandlePtr, MonoField field)
        {
            object obj = GCHandle.FromIntPtr(objGcHandlePtr).Target;
            FieldInfo f = NativeFieldToFieldInfo(field);
            return (T)f.GetValue(obj);
        }
        [UnmanagedCallersOnly]
        public static IntPtr GetName(MonoField field)
        {
            return NativeStringUtils.CreateString(Main.monoReflectionManager.idToTypeDic[field.objectTypeId].GetFields()[field.id].Name);
        }
        [UnmanagedCallersOnly]
        public static uint _GetType(MonoField field)
        {
            return Main.monoReflectionManager.typeToIdDic[NativeFieldToFieldInfo(field).FieldType];
        }

        [UnmanagedCallersOnly]
        public static void SetInt32Value(IntPtr objGcHandlePtr, MonoField field, int value)
        {
            FieldSetValue(objGcHandlePtr, field, value);
        }
        [UnmanagedCallersOnly]
        public static int GetInt32Value(IntPtr objGcHandlePtr, MonoField field)
        {
            return FieldGetValue<int>(objGcHandlePtr, field);
        }
        [UnmanagedCallersOnly]
        public static void SetUint32Value(IntPtr objGcHandlePtr, MonoField field, uint value)
        {
            FieldSetValue(objGcHandlePtr, field, value);
        }
        [UnmanagedCallersOnly]
        public static uint GetUint32Value(IntPtr objGcHandlePtr, MonoField field)
        {
            return FieldGetValue<uint>(objGcHandlePtr, field);
        }
        [UnmanagedCallersOnly]
        public static void SetFloatValue(IntPtr objGcHandlePtr, MonoField field, float value)
        {
            FieldSetValue(objGcHandlePtr, field, value);
        }
        [UnmanagedCallersOnly]
        public static float GetFloatValue(IntPtr objGcHandlePtr, MonoField field)
        {
            return FieldGetValue<float>(objGcHandlePtr, field);
        }
        [UnmanagedCallersOnly]
        public static void SetBooleanValue(IntPtr objGcHandlePtr, MonoField field, NativeBool value)
        {
            FieldSetValue(objGcHandlePtr, field, (bool)value);
        }
        [UnmanagedCallersOnly]
        public static NativeBool GetBooleanValue(IntPtr objGcHandlePtr, MonoField field)
        {
            return new NativeBool(FieldGetValue<bool>(objGcHandlePtr, field));
        }
        [UnmanagedCallersOnly]
        public static void SetStringValue(IntPtr objGcHandlePtr, MonoField field, IntPtr value)
        {
            FieldSetValue(objGcHandlePtr, field, NativeStringUtils.GetString(value));
        }
        [UnmanagedCallersOnly]
        public static IntPtr GetStringValue(IntPtr objGcHandlePtr, MonoField field)
        {
            return NativeStringUtils.CreateString(FieldGetValue<string>(objGcHandlePtr, field));
        }
    }

    [StructLayout(LayoutKind.Sequential)]
    public unsafe struct NativeBool
    {
        public byte data;

        public const byte FalseValue = 0;
        public const byte TrueValue = 1;

        public NativeBool() : this(false)
        {
            
        }
        public NativeBool(bool value)
        {
            data = value ? TrueValue : FalseValue;
        }

        public static bool GetValue(NativeBool b)
        {
            return b.data == TrueValue;
        }

        public override bool Equals([NotNullWhen(true)] object obj)
        {
            return base.Equals(obj);
        }
        public override int GetHashCode()
        {
            return base.GetHashCode();
        }
        public static implicit operator bool(NativeBool b)
        {
            return GetValue(b);
        }
        public static bool operator ==(NativeBool a, bool b){
            return (bool)a == b;
        }
        public static bool operator !=(NativeBool a, bool b){
            return (bool)a != b;
        }
    }
}
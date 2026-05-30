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
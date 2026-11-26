/***********************************************************/
#ifndef		__MATHUTILS_H
#define		__MATHUTILS_H
/***********************************************************/
#include    "DataTypeDef.h"
#include    <stdint.h>
/***********************************************************/
#define     GLOBAL_Q_NUM    24
/***********************************************************/
#define     Q_Max           ((1u << GLOBAL_Q_NUM) - 1)
/***********************************************************/
typedef     s32     q_t;
typedef     s64     q64_t;
/***********************************************************/
//#define     Q_CONST(x)      ((q_t)((x) * (1UL << GLOBAL_Q_NUM)))
#define     Float2Q(x)      ((q_t)((x) * (1UL << GLOBAL_Q_NUM)))
#define     Q2Float(x)      ((float)((x) / (1UL << GLOBAL_Q_NUM)))
/***********************************************************/
#define     Q_MUL(a,b)      ((q_t)(((q64_t)(a) * (q64_t)(b)) >> GLOBAL_Q_NUM))
#define     Q_DIV(a, b)     ((q_t)((((q64_t)(a)) << GLOBAL_Q_NUM) / (q64_t)(b)))
/***********************************************************/
#define		C_PI				(3.1415926f)
#define		C_2PI				(2*C_PI)
#define		C_Q_PI				Float2Q(3.1415926f)
#define		C_Q_2PI				Float2Q(6.2831853f)
#define     C_SQRT3           	(1.7320508076f)
#define		C_Q_SQRT3			Float2Q(C_SQRT3)
#define     ONE_OVER_SQRT3      Float2Q(0.5773502692f)
#define     TWO_OVER_THREE      Float2Q(0.6666666667f)
/***********************************************************/
#define     ANGLE_MASK         ((1u << GLOBAL_Q_NUM) - 1)      // 0x00FFFFFF
#define     ANGLE_90           (1u << (GLOBAL_Q_NUM - 2))      // 0x00400000
#define     ANGLE_180          (1u << (GLOBAL_Q_NUM - 1))      // 0x00800000
#define     ANGLE_270          (3u << (GLOBAL_Q_NUM - 2))      // 0x00C00000
#define     ANGLE_360          (1u << GLOBAL_Q_NUM)            // 0x01000000
#define     ANGLE_360          (1u << GLOBAL_Q_NUM)            // 0x01000000
#define     ANGLE_60            ((q_t)(((u64)1u << GLOBAL_Q_NUM) / 6u))       // p/3
#define     ANGLE_120           ((q_t)(((u64)1u << GLOBAL_Q_NUM) / 3u))       // 2p/3
#define     ANGLE_240           ((q_t)(((u64)1u << GLOBAL_Q_NUM) * 2u / 3u))  // 4p/3
#define     ANGLE_300           ((q_t)(((u64)1u << GLOBAL_Q_NUM) * 5u / 6u))  // 5p/3
/***********************************************************/
extern q_t get_sin(q_t angle);
extern q_t get_cos(q_t angle);
extern void sin_test(void);
/***********************************************************/
static inline q_t Qmul(q_t a, q_t b)
{
    return (q_t)(((s64)a * (s64)b) >> GLOBAL_Q_NUM);
}
/***********************************************************/
static inline void clarke_3ph(q_t ia, q_t ib, q_t ic,
                              q_t *i_alpha, q_t *i_beta)
{
//    Ialpha = (2/3)*(1*Ia-cos60*Ib-cos60*Ic)
//    Ibeta = (2/3)*(0*Ia+cos30*Ib-cos30*Ic)

    q_t alpha_sum = ia - (q_t)((ib + ic) >> 1);   // ia - 0.5(ib+ic)
    q_t beta_diff = ib - ic;

    *i_alpha = Qmul(alpha_sum, TWO_OVER_THREE);
    *i_beta  = Qmul(beta_diff, ONE_OVER_SQRT3);
}
/***********************************************************/
static inline void park(q_t i_alpha, q_t i_beta, q_t angle,
                        q_t *i_d, q_t *i_q)
{
    q_t s = get_sin(angle);   // Q24
    q_t c = get_cos(angle);   // Q24

    //Park Transform
    //Id = Ialpha*cos(theta)+Ibeta*sin(theta)
    //Iq = -Ialpha*sin(theta)+Ibeta*cos(theta)

    *i_d = Qmul(i_alpha, c) + Qmul(i_beta,  s);
    *i_q = Qmul(i_beta,  c) - Qmul(i_alpha, s);
}
/***********************************************************/
static inline void ipark(q_t v_d, q_t v_q, q_t angle,q_t *v_alpha, q_t *v_beta)
{
    q_t QL_Sin = get_sin(angle);
    q_t QL_Cos = get_cos(angle);
    
    // Inverse Park
    // Valpha = Vd*cos(theta) - Vq*sin(theta)
    // Vbeta  = Vd*sin(theta) + Vq*cos(theta)
    
    *v_alpha = Qmul(v_d, QL_Cos) - Qmul(v_q,QL_Sin);
    *v_beta = Qmul(v_d, QL_Sin) + Qmul(v_q,QL_Cos);
}
/***********************************************************/
#endif
/***********************************************************/

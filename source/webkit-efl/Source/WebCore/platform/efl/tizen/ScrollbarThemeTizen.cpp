/*
 * Copyright (C) 2008 Apple Inc. All Rights Reserved.
 * Copyright (C) 2008 INdT - Instituto Nokia de Tecnologia
 * Copyright (C) 2009-2010 ProFUSION embedded systems
 * Copyright (C) 2009-2010 Samsung Electronics
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY APPLE INC. ``AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL APPLE INC. OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY
 * OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "config.h"
#include "ScrollbarThemeTizen.h"

#if ENABLE(TIZEN_OVERFLOW_SCROLLBAR)
#include "FrameView.h"
#include "Scrollbar.h"
#else
#include "NotImplemented.h"
#include "ScrollbarTheme.h"
#endif

namespace WebCore {

ScrollbarTheme* ScrollbarTheme::nativeTheme()
{
#if ENABLE(TIZEN_OVERFLOW_SCROLLBAR)
    static ScrollbarThemeTizen theme;
    return &theme;
#else
    notImplemented();
    DEFINE_STATIC_LOCAL(ScrollbarTheme, theme, ());
    return &theme;
#endif
}

#if ENABLE(TIZEN_OVERFLOW_SCROLLBAR)
Color ScrollbarThemeTizen::m_thumbColor(10, 107, 153, 255);
IntSize ScrollbarThemeTizen::m_thumbPositionOffset(2, 2);
IntSize ScrollbarThemeTizen::m_thumbSizeOffset(4, 4);

#if ENABLE(TIZEN_CIRCLE_DISPLAY_SCROLLBAR)
static const int cScrollbarThickness[] = {8, 8, 64};
Color ScrollbarThemeTizen::m_backgroundColor(249, 249, 249, 38);
int ScrollbarThemeTizen::m_scrollbarAngleScope(60);
int ScrollbarThemeTizen::m_margin(1);
IntSize ScrollbarThemeTizen::m_circularThumbSizeOffset(10, 4);
#else
static const int cScrollbarThickness[] = {8, 8};
#endif


int ScrollbarThemeTizen::scrollbarThickness(ScrollbarControlSize controlSize)
{
    return cScrollbarThickness[controlSize];
}

IntRect ScrollbarThemeTizen::trackRect(ScrollbarThemeClient* scrollbar, bool)
{
    return scrollbar->frameRect();
}

#if ENABLE(TIZEN_CIRCLE_DISPLAY_SCROLLBAR)
void ScrollbarThemeTizen::paintScrollbarBackground(GraphicsContext* context, ScrollbarThemeClient* client)
{
    if (client->controlSize() != CircularScrollbar)
        return;

    if(client->parent()) {
        FrameView* view = static_cast<FrameView*>(client->parent());
        if(view->hasViewportConstrainedObjects())
            return;
    }

    context->save();

    context->setStrokeColor(m_backgroundColor, ColorSpaceDeviceRGB);
    context->setFillColor(Color(0, 0, 0, 0), ColorSpaceDeviceRGB);
    context->setLineCap(RoundCap);
    context->setStrokeThickness(circularThumbSizeOffset().width());

    float angle = scrollbarAngleScope() * (piFloat / 180.0);
    int gap = margin() + circularThumbSizeOffset().width() / 2;

    int xPosition = client->frameRect().x();
    int yPosition = client->frameRect().y();
    int offsetFromScrollPosition = 360 - cScrollbarThickness[CircularScrollbar];

    if (client->orientation() == VerticalScrollbar) {
        xPosition -= offsetFromScrollPosition;
        context->drawEllipse(IntRect(xPosition + gap, yPosition + gap, 360 - gap * 2 , 360 - gap * 2), -angle / 2, angle / 2);
    } else {
        yPosition -= offsetFromScrollPosition;
        context->drawEllipse(IntRect(xPosition + gap, yPosition + gap, 360 - gap * 2 , 360 - gap * 2), piFloat / 2 - angle / 2, piFloat / 2 + angle / 2);
    }

    context->restore();
}
#endif

void ScrollbarThemeTizen::paintThumb(GraphicsContext* context, ScrollbarThemeClient* scrollbar, const IntRect& thumbRect)
{
#if ENABLE(TIZEN_CIRCLE_DISPLAY_SCROLLBAR)
    if (scrollbar->controlSize() == CircularScrollbar)
        return;
#endif

    if (scrollbar->enabled()) {
        IntRect paintRect = thumbRect;
        paintRect.contract(m_thumbSizeOffset);
        paintRect.move(m_thumbPositionOffset);

        context->fillRect(paintRect, m_thumbColor, ColorSpaceDeviceRGB);
    }
}

#endif // ENABLE(TIZEN_OVERFLOW_SCROLLBAR)

} // namespace WebCore
